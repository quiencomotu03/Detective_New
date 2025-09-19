// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DataAsset_StartupDataBase.generated.h"


class UGameplayEffect;

/**
 * 
 */
UCLASS()
class GAS_PREV_API UDataAsset_StartupDataBase : public UDataAsset
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(class UMainAbilitySystemComponent* InASCToGive, int32 ApplyLevel = 1);

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category ="StartUpData")
	TArray<TSubclassOf<class UMainGameplayAbility>> ActivateOnGivenAbilities;

	UPROPERTY(EditDefaultsOnly, Category ="StartUpData")
	TArray<TSubclassOf<UMainGameplayAbility>> ReactiveAbilities;

	UPROPERTY(EditDefaultsOnly, Category ="StartUpData")
	TArray<TSubclassOf<UGameplayEffect>> StartUpGameplayEffects;

	void GrantAbilities(const TArray<TSubclassOf<class UMainGameplayAbility>>& InAbilitiesToGive,
		UMainAbilitySystemComponent* InASCToGive, int32 ApplyLevel=1);
	
};
