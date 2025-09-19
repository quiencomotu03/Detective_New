// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "MainDataAsset_InputConfig.h"
#include "GameplayTagContainer.h" // FGameplayTag 사용
#include "InputAction.h" // UInputAction 사용
#include "MainEnhancedInputComponent.generated.h"

/**
 * 
 */
UCLASS()
class GAS_PREV_API UMainEnhancedInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	template<class UserObject, typename FuncType>
	void BindNativeInputAction(const UMainDataAsset_InputConfig* InInputConfig,const FGameplayTag& InInputTag,ETriggerEvent TriggerEvent, UserObject* ContextObject, FuncType Func);

	template<class UserObject, typename CallbackFunc>
	void BindAbilityInputAction(const UMainDataAsset_InputConfig* InInputConfig,
	                            UserObject* ContextObject, CallbackFunc InputPressedFunc,
	                            CallbackFunc InputReleasedFunc);
	
};


template<class UserObject, typename FuncType>
inline void UMainEnhancedInputComponent::BindNativeInputAction(const UMainDataAsset_InputConfig* InInputConfig, const FGameplayTag& InInputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, FuncType Func)
{
	checkf(InInputConfig,TEXT("Input config data asset is null,can not proceed with binding"));
	if (UInputAction* FoundAction = InInputConfig->FindNativeInputActionByTag(InInputTag))
	{
		BindAction(FoundAction,TriggerEvent,ContextObject,Func);
	}
}

template <class UserObject, typename CallbackFunc>
inline void UMainEnhancedInputComponent::BindAbilityInputAction(const UMainDataAsset_InputConfig* InInputConfig,
	UserObject* ContextObject, CallbackFunc InputPressedFunc, CallbackFunc InputReleasedFunc)
{
	checkf(InInputConfig, TEXT("Input config data asset is null, not able to process"));
	for (const FMainInputActionConfig& AbilityInputActionConfig : InInputConfig->AbilityInputActions)
	{
		if(!AbilityInputActionConfig.IsValid()) continue;
		BindAction(AbilityInputActionConfig.InputAction, ETriggerEvent::Started, ContextObject, InputPressedFunc, AbilityInputActionConfig.InputTag);
		BindAction(AbilityInputActionConfig.InputAction, ETriggerEvent::Completed, ContextObject, InputReleasedFunc, AbilityInputActionConfig.InputTag);
	}
}

