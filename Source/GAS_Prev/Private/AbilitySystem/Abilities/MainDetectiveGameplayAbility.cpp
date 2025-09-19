// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MainDetectiveGameplayAbility.h"
#include "BasicPlayerController.h"
#include "MainCharacter.h"
#include "MainGameplayTags.h"
#include "AbilitySystem/MainAbilitySystemComponent.h"

AMainCharacter* UMainDetectiveGameplayAbility::GetMainCharacterFromActorInfo()
{
	if (!CachedMainCharacter.IsValid())
	{
		CachedMainCharacter = Cast<AMainCharacter>(CurrentActorInfo->AvatarActor);
	}

	return CachedMainCharacter.IsValid() ? CachedMainCharacter.Get() : nullptr;
}

ABasicPlayerController* UMainDetectiveGameplayAbility::GetMainControllerFromActorInfo()
{
	if (!CachedMainController.IsValid())
	{
		CachedMainController = Cast<ABasicPlayerController>(CurrentActorInfo->AvatarActor);
	}
	return CachedMainController.IsValid() ? CachedMainController.Get() : nullptr;
}

UDetectiveCombatComponent* UMainDetectiveGameplayAbility::GetDetectiveCombatComponentFromActorInfo()
{
	return GetMainCharacterFromActorInfo()->GetDetectiveCombat();
}

ABasicPlayerController* UMainDetectiveGameplayAbility::GetDetectivePlayerControllerFromActorInfo()
{
	if(!CachedMainController.IsValid())
	{
		CachedMainController =Cast<ABasicPlayerController>(CurrentActorInfo->PlayerController);
	}
	return CachedMainController.IsValid() ? CachedMainController.Get() : nullptr;
}

FGameplayEffectSpecHandle UMainDetectiveGameplayAbility::MakeDetectiveDamageEffectSpecHandle(
	TSubclassOf<UGameplayEffect> EffectClass, float InWeaponBaseDamage, FGameplayTag InCurrentAttackTypeTag,
	int32 InUsedComboCount)
{
	check(EffectClass);
	FGameplayEffectContextHandle ContextHandle = GetMainAbilitySystemComponentFromActorInfo()->MakeEffectContext();
	ContextHandle.SetAbility(this);
	ContextHandle.AddSourceObject(GetAvatarActorFromActorInfo());
	ContextHandle.AddInstigator(GetAvatarActorFromActorInfo(), GetAvatarActorFromActorInfo());

	FGameplayEffectSpecHandle EffectSpecHandle = GetMainAbilitySystemComponentFromActorInfo()->MakeOutgoingSpec(
		EffectClass,
		GetAbilityLevel(),
		ContextHandle);

	EffectSpecHandle.Data->SetSetByCallerMagnitude(
		MainGameplayTags::Shared_SetByCaller_BaseDamage,
		InWeaponBaseDamage);

	if(InCurrentAttackTypeTag.IsValid())
	{
		EffectSpecHandle.Data->SetSetByCallerMagnitude(InCurrentAttackTypeTag, InUsedComboCount);
	}
	return EffectSpecHandle;
}


