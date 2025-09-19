// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AdvMovementComponent.generated.h"

/**
 * 
 */
UCLASS(BLueprintable, BlueprintType)
class GAS_PREV_API UAdvMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:

	void InitializeComponent();
	
	UFUNCTION(BlueprintPure, Category = "Map")
	bool FindWall(FVector& OutWallNormal, bool& bHitUpper, bool& bHitLower, float MinTraceLength=50.f, float MaxTrace=300.f)const;
	
};
