// Copyright Epic Games, Inc. All Rights Reserved.

#include "GAS_PrevGameMode.h"
#include "GAS_PrevCharacter.h"
#include "UObject/ConstructorHelpers.h"

AGAS_PrevGameMode::AGAS_PrevGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
