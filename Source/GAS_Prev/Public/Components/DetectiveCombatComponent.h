// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/PawnCombatComponent.h"
#include "DetectiveCombatComponent.generated.h"


class AMainDetectiveWeapon;

/**
 * 
 */
UCLASS()
class GAS_PREV_API UDetectiveCombatComponent : public UPawnCombatComponent
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category = "Detective|Weapon")
	AMainDetectiveWeapon* GetDetectiveCarriedWeaponByTag(FGameplayTag InWeaponTag) const;

	UFUNCTION(BlueprintCallable, Category = "Detective|Combat")
	AMainDetectiveWeapon* GetDetectiveCurrentEquippedWeapon();

	UFUNCTION(BlueprintCallable, Category = "Detective|Combat")
	float GetDetectiveCurrentEquippWeaponDamageAtLevel(float InLevel) const;
	

	virtual void OnHitTargetActor(AActor* HitActor) override;
	virtual void OnWeaponPulledFromTargetActor(AActor* InteractedActor) override;
	
};
