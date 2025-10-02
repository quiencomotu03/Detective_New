// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MFGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class GAS_PREV_API UMFGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UMFGameInstance();

	virtual void Init() override;
	virtual void Shutdown() override;

	//GameManager 접근
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Manager")
	class UMFGameManager* GetGameManager() const;

	//콘솔 명령 등록
	void RegisterConsoleCommands();
	void UnregisterConsoleCommands();
	
	/* // 저장/로드
	UFUNCTION(BlueprintCallable, Category = "Save")
	bool SaveGame(const FString& SlotName = TEXT("SaveSlot1"));

	UFUNCTION(BlueprintCallable, Category = "Save")
	bool LoadGame(const FString& SlotName = TEXT("SaveSlot1"));

	UFUNCTION(BlueprintCallable, Category = "Save")
	void NewGame();*/

protected:
	UPROPERTY()
	FString CurrentSaveSlot;


private:
	TUniquePtr<FAutoConsoleCommandWithWorldAndArgs> CC_CollectEvidence;
	TUniquePtr<FAutoConsoleCommandWithWorldAndArgs> CC_Save;
	TUniquePtr<FAutoConsoleCommandWithWorldAndArgs> CC_Load;
};
