// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/DataAsset_StartupDataBase.h"
#include "DataAsset_EnemyStartupData.generated.h"

class UMainEnemyGameplayAbility;
/**
 * 
 */
UCLASS()
class GAS_PREV_API UDataAsset_EnemyStartupData : public UDataAsset_StartupDataBase
{
	GENERATED_BODY()

public:

	virtual void GiveToAbilitySystemComponent(class UMainAbilitySystemComponent* InASCToGive, int32 ApplyLevel) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "StartupData")
	TArray<TSubclassOf<UMainEnemyGameplayAbility>> EnemyCombatAbilities;
	
};
