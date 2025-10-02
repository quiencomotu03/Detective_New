// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "MFSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class GAS_PREV_API UMFSaveGame : public USaveGame
{
	GENERATED_BODY()

public:

	UMFSaveGame();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveGame")
	TArray<FName> CollectedEvidenceIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveGame")
	TSet<FName> CompletedPuzzles;

	UPROPERTY()
	int32 CurrentChapter;

	UPROPERTY()
	FString SaveSlotName;
	
};
