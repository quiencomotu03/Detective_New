// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstances/Main/MainLinkedAnimLayer.h"
#include "AnimInstances/MainDetectiveAnimInstance.h"

UMainDetectiveAnimInstance* UMainLinkedAnimLayer::GetDetectiveAnimInstance() const
{
	return Cast<UMainDetectiveAnimInstance>(GetOwningComponent()->GetAnimInstance());
}
