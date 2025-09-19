// Fill out your copyright notice in the Description page of Project Settings.


#include "MainDataAsset_InputConfig.h"
#include "InputAction.h"
#include "GameplayTags.h"

UInputAction* UMainDataAsset_InputConfig::FindNativeInputActionByTag(const FGameplayTag& InInputTag) const
{

	// NativeInputActions 배열에서 태그를 검색
	for (const FMainInputActionConfig& InputActionConfig : NativeInputActions)
	{
		// 입력 태그와 매칭되는 경우
		if (InputActionConfig.InputTag == InInputTag && InputActionConfig.InputAction)
		{
			return InputActionConfig.InputAction; // Valid한 InputAction 반환
		}
	}

	// 검색 결과가 없으면 null 반환
	return nullptr;
	
}
