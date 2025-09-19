// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "DetectiveTypes/DetectiveEnumTypes.h"
#include "Components/PawnCombatComponent.h"
#include "MainGameplayAbility.generated.h"

class UPawnCombatComponent;
class UMainAbilitySystemComponent;

UENUM(BlueprintType)
enum class EMainAbilityActivationPolicy :uint8
{
	EMAAP_OnTriggered,
	EMAAP_OnGiven
};

UCLASS()
class GAS_PREV_API UMainGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

protected:
	
	//~Begin UGameplayAbility Interface
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~End UGameplayAbility Interface

	UPROPERTY(EditDefaultsOnly, Category ="MainAbility")
	EMainAbilityActivationPolicy AbilityActivationPolicy=EMainAbilityActivationPolicy::EMAAP_OnTriggered;

	UFUNCTION(BlueprintPure, Category="Detective|Ability")
	UPawnCombatComponent* GetPawnCombatComponentFromActorInfo() const;

	UFUNCTION(BlueprintPure, Category = "Detective|Ability")
	UMainAbilitySystemComponent* GetMainAbilitySystemComponentFromActorInfo() const;

	FActiveGameplayEffectHandle NativeApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle);

	UFUNCTION(BlueprintCallable, Category = "Detective|Ability", meta = (DisplayName = "Apply Gameplay Effect Spec Handle To Target Actor", ExpandEnumAsExecs = "OutSuccessType"))
	FActiveGameplayEffectHandle BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle, EDetectiveSuccessType& OutSuccessType);
	
};
