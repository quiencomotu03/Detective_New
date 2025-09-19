// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/DataAsset_EnemyStartupData.h"
#include "AbilitySystem/MainAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/MainEnemyGameplayAbility.h"
#include "GameplayAbilitySpec.h"

void UDataAsset_EnemyStartupData::GiveToAbilitySystemComponent(class UMainAbilitySystemComponent* InASCToGive,
                                                               int32 ApplyLevel)
{
	Super::GiveToAbilitySystemComponent(InASCToGive, ApplyLevel);

	if (!EnemyCombatAbilities.IsEmpty())
	{
		for(const TSubclassOf<UMainEnemyGameplayAbility>& AbilityClass : EnemyCombatAbilities)
		{
			if(!AbilityClass) continue;
			FGameplayAbilitySpec AbilitySpec(AbilityClass);
			AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();
			AbilitySpec.Level = ApplyLevel;

			InASCToGive->GiveAbility(AbilitySpec);
		}
	}
}
