// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstances/MainDetectiveAnimInstance.h"
#include "MainCharacter.h"

void UMainDetectiveAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	if (OwningCharacter)
	{
		OwningMainCharacter = Cast<AMainCharacter>(OwningCharacter);
	}
}

void UMainDetectiveAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
	if (bHasAcceleration)
	{
		IdleElpasedTime = 0.f;
		bShouldEnterRelaxState = false;
	}
	else
	{
		IdleElpasedTime += DeltaSeconds;
		bShouldEnterRelaxState = (IdleElpasedTime >= EnterRelaxtStateThreshold);
	}
}
