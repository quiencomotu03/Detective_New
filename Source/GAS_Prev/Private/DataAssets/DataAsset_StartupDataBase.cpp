// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/DataAsset_StartupDataBase.h"
#include "AbilitySystem/Abilities/MainGameplayAbility.h"
#include "AbilitySystem/MainAbilitySystemComponent.h"

void UDataAsset_StartupDataBase::GiveToAbilitySystemComponent(class UMainAbilitySystemComponent* InASCToGive,
                                                              int32 ApplyLevel)
{
	check(InASCToGive);

	// Grant ActivateOnGivenAbilities
	UE_LOG(LogTemp, Log, TEXT("Processing ActivateOnGivenAbilities..."));
	GrantAbilities(ActivateOnGivenAbilities, InASCToGive, ApplyLevel);
	// Grant ReactiveAbilities
	UE_LOG(LogTemp, Log, TEXT("Processing ReactiveAbilities..."));
	GrantAbilities(ReactiveAbilities, InASCToGive, ApplyLevel);

	if(!StartUpGameplayEffects.IsEmpty())
	{
		for (const TSubclassOf<UGameplayEffect>& EffectClass : StartUpGameplayEffects)
		{
			if (!EffectClass) 
			{
				UE_LOG(LogTemp, Warning, TEXT("Invalid GameplayEffect class in StartUpGameplayEffects."));
				continue;
			}
			UGameplayEffect* EffectCDO = EffectClass->GetDefaultObject<UGameplayEffect>();
			check(EffectCDO);
			InASCToGive->ApplyGameplayEffectToSelf(
				EffectCDO, ApplyLevel, InASCToGive->MakeEffectContext());
			// Debug message for tracking
			UE_LOG(LogTemp, Log, TEXT("Applied GameplayEffect: %s at level %d"), *EffectCDO->GetName(), ApplyLevel);
		}
	}
	// Debug message to confirm completion
	UE_LOG(LogTemp, Log, TEXT("Abilities and Effects granted to %s"), *InASCToGive->GetOwner()->GetName());
}

void UDataAsset_StartupDataBase::GrantAbilities(
	const TArray<TSubclassOf<class UMainGameplayAbility>>& InAbilitiesToGive, UMainAbilitySystemComponent* InASCToGive,
	int32 ApplyLevel)
{
	if (InAbilitiesToGive.IsEmpty()) return;

	for(const TSubclassOf<UMainGameplayAbility>& Ability : InAbilitiesToGive)
	{
		if(!Ability) continue;
		//UE_LOG(LogTemp, Warning, TEXT("GrantAbilities: Ability to give: %s"), *Ability->GetName());
		
		FGameplayAbilitySpec AbilitySpec(Ability);
		AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;

		InASCToGive->GiveAbility(AbilitySpec);
		//GiveAbility는 FGameplayAbilitySpec을 통해 UMainAbilitySystemComponent에 능력을 추가.
		//능력이 AbilitySystemComponent에 추가될 때 UGameplayAbility::OnGiveAbility 자동으로 호출
		// 추가된 로그
		//UE_LOG(LogTemp, Warning, TEXT("Ability %s granted to ASC"), *Ability->GetName());
		// Debug message to confirm ability granted
		// Ability의 이름 출력 (Ability->GetName() 사용)
		UE_LOG(LogTemp, Log, TEXT("Granted Ability: %s at level %d"), *Ability->GetName(), ApplyLevel);
	}
}
