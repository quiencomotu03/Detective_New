// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "DetectiveStructTypes.h"
#include "MainAbilitySystemComponent.generated.h"

/**
 * 
 */
UCLASS()
class GAS_PREV_API UMainAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	void OnAbilityInputPressed(const FGameplayTag& InInputTag);
	void OnAbilityInputReleased(const FGameplayTag& InInputTag);

	UFUNCTION(BlueprintCallable, Category = "Detective|Ability", meta = (ApplyLevel  = "1"))
	void GrantDetectiveWeaponAbilities(const TArray<FDetectiveAbilitySet>& InDefaultWeaponAbilities, int32 Applylevel,
		TArray<FGameplayAbilitySpecHandle>&  OutGrantedAbilitySpecHandles);

	UFUNCTION(BlueprintCallable, Category = "Detective|Ability")
	void RemovedGrantedHeroWeaponAbilities(UPARAM(ref) TArray<FGameplayAbilitySpecHandle>& InSpecHandlesToRemove);

	UFUNCTION(BlueprintCallable, Category = "Detective|Ability")
	bool TryActivateAbilityByTag(FGameplayTag AbilityTagToActivate);
};
