// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/MainGameplayAbility.h"
#include "MainDetectiveGameplayAbility.generated.h"


class AMainCharacter;
class UDetectiveCombatComponent;
class ABasicPlayerController;

/**
 * 
 */
UCLASS()
class GAS_PREV_API UMainDetectiveGameplayAbility : public UMainGameplayAbility
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, Category ="Detective|Ability")
	AMainCharacter* GetMainCharacterFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "Detective|Ability")
	ABasicPlayerController* GetMainControllerFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "Detective|Ability")
	UDetectiveCombatComponent* GetDetectiveCombatComponentFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "Detective|Ability")
	ABasicPlayerController* GetDetectivePlayerControllerFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "Detective|Ability")
	FGameplayEffectSpecHandle MakeDetectiveDamageEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass, float InWeaponBaseDamage,
		FGameplayTag InCurrentAttackTypeTag, int32 InUsedComboCount);

	
	
private:
	TWeakObjectPtr<AMainCharacter> CachedMainCharacter;
	TWeakObjectPtr<ABasicPlayerController> CachedMainController;
	
};
