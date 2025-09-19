// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MainGameplayAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/MainAbilitySystemComponent.h"
#include "Components/PawnCombatComponent.h"


void UMainGameplayAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

	if (AbilityActivationPolicy == EMainAbilityActivationPolicy::EMAAP_OnGiven)
	{
		FString EnumAsString;
		if (StaticEnum<EMainAbilityActivationPolicy>())
		{
			EnumAsString = StaticEnum<EMainAbilityActivationPolicy>()->GetNameStringByValue((int64)AbilityActivationPolicy);
			//UE_LOG(LogTemp, Warning, TEXT("Activation Policy: %s"), *EnumAsString);
		}
		else
		{
			//UE_LOG(LogTemp, Error, TEXT("StaticEnum for EMainAbilityActivationPolicy is null."));
		}

		if (ActorInfo && !Spec.IsActive())
		{
			//UE_LOG(LogTemp, Warning, TEXT("Trying to activate ability."));
			ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
		}
	}
}

void UMainGameplayAbility::EndAbility(const FGameplayAbilitySpecHandle Handle,
                                      const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                      bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	
	if(AbilityActivationPolicy ==  EMainAbilityActivationPolicy::EMAAP_OnGiven)
	{
		if(ActorInfo)
		{
			ActorInfo->AbilitySystemComponent->ClearAbility(Handle);
		}
	}
}

UPawnCombatComponent* UMainGameplayAbility::GetPawnCombatComponentFromActorInfo() const
{
	return GetAvatarActorFromActorInfo()->FindComponentByClass<UPawnCombatComponent>();
}

UMainAbilitySystemComponent* UMainGameplayAbility::GetMainAbilitySystemComponentFromActorInfo() const
{
	return Cast<UMainAbilitySystemComponent>(CurrentActorInfo->AbilitySystemComponent);
}

FActiveGameplayEffectHandle UMainGameplayAbility::NativeApplyEffectSpecHandleToTarget(AActor* TargetActor,
	const FGameplayEffectSpecHandle& InSpecHandle)
{
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);;
	check(TargetASC && InSpecHandle.IsValid());
	return GetMainAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(
		*InSpecHandle.Data,
		TargetASC);
}

FActiveGameplayEffectHandle UMainGameplayAbility::BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor,
	const FGameplayEffectSpecHandle& InSpecHandle, EDetectiveSuccessType& OutSuccessType)
{
	FActiveGameplayEffectHandle ActiveGameplayEffectHandle = NativeApplyEffectSpecHandleToTarget(TargetActor,InSpecHandle);
	OutSuccessType = ActiveGameplayEffectHandle.WasSuccessfullyApplied() ? EDetectiveSuccessType::Successful :EDetectiveSuccessType::Failed;
	return ActiveGameplayEffectHandle;
}



