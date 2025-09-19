// Fill out your copyright notice in the Description page of Project Settings.


#include "BasicPlayerController.h"

ABasicPlayerController::ABasicPlayerController()
{
	DetectiveTeamId = FGenericTeamId(0);
}

FGenericTeamId ABasicPlayerController::GetGenericTeamId() const
{
	return DetectiveTeamId;
}
