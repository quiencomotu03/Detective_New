// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DetectiveStructTypes.h"
#include "Item/Weapons/WeaponBase.h"
#include "GameplayAbilitySpecHandle.h"
#include "MainDetectiveWeapon.generated.h"


/**
 * 
 */
UCLASS()
class GAS_PREV_API AMainDetectiveWeapon : public AWeaponBase
{
	GENERATED_BODY()

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "WeaponData")
	FDetectiveWeaponData DetectiveWeaponData;

	UFUNCTION(BlueprintCallable)
	void AssignGrantedAbilitySpecHandles(const TArray<FGameplayAbilitySpecHandle>& InSpecHandle);

	UFUNCTION(BlueprintPure)
	TArray<FGameplayAbilitySpecHandle> GetGrantedAbilitySpecHandles() const;


private:
	TArray<FGameplayAbilitySpecHandle> GrantedAbilitySpecHandles;
	
};
