// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "MainDataAsset_InputConfig.generated.h"

class UInputAction;
class UInputComponent;
class UInputMappingContext;

USTRUCT(BlueprintType)
struct FMainInputActionConfig
{
	GENERATED_BODY()
	
	//Unreal Engine에서 사용되는 구조체로, 기본적으로 값 타입(value type)으로 설계. TObjectPtr로 감싸질 필요가 없음
	//TObjectPtr<FGameplayTag> InputTag;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "InputTag"))
	FGameplayTag InputTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> InputAction;

	bool IsValid() const
	{
		return InputTag.IsValid() && InputAction;
	}
	
};


/**
 * 
 */
UCLASS()
class UMainDataAsset_InputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputMappingContext> DefaultInputMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "InputTag"))
	TArray<FMainInputActionConfig> NativeInputActions;
	
	UInputAction* FindNativeInputActionByTag(const FGameplayTag& InInputTag) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FMainInputActionConfig> AbilityInputActions;
};
