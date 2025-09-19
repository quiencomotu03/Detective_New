// Fill out your copyright notice in the Description page of Project Settings.


#include "Test/AdvMovementComponent.h"

void UAdvMovementComponent::InitializeComponent()
{
	Super::InitializeComponent();

	
	
}

bool UAdvMovementComponent::FindWall(FVector& OutWallNormal, bool& bHitUpper, bool& bHitLower, float MinTraceLength,
                                     float MaxTrace) const
{
	return true;
}
