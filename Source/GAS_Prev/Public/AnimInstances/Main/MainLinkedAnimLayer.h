// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstances/BaseAnimInstance.h"
#include "AnimInstances/MainDetectiveAnimInstance.h"
#include "MainLinkedAnimLayer.generated.h"

class UMainDetectiveAnimInstance;

/**
 * 
 */
UCLASS()
class GAS_PREV_API UMainLinkedAnimLayer : public UBaseAnimInstance
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintPure, meta=(BlueprintThreadSafe))
	UMainDetectiveAnimInstance* GetDetectiveAnimInstance() const;
	
};
