// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/DataAsset_DetectiveStartupData.h"

#include "GameplayAbilitySpec.h"
#include "MainDataAsset_InputConfig.h"
#include "AbilitySystem/Abilities/MainGameplayAbility.h"
#include "AbilitySystem/MainAbilitySystemComponent.h"


void UDataAsset_DetectiveStartupData::GiveToAbilitySystemComponent(class UMainAbilitySystemComponent* InASCToGive,
                                                                   int32 ApplyLevel)
{
	Super::GiveToAbilitySystemComponent(InASCToGive, ApplyLevel);
	for (const FDetectiveAbilitySet& AbilitySet : DetectiveStartUpAbilities)
	{
		if(!AbilitySet.IsValid()) continue;
		
		FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
		AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;
		AbilitySpec.DynamicAbilityTags.AddTag(AbilitySet.InputTag);

		InASCToGive->GiveAbility(AbilitySpec);
	}
}
