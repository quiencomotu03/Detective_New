// Fill out your copyright notice in the Description page of Project Settings.


#include "GameInstances/MFGameInstance.h"
#include "GameInstances/MFGameManager.h"

UMFGameInstance::UMFGameInstance()
{
	CurrentSaveSlot = TEXT("SaveSlot1");
}

void UMFGameInstance::Init()
{
	Super::Init();
	UE_LOG(LogTemp, Log, TEXT("MFGameInstance Initialized"));
	RegisterConsoleCommands();
}

void UMFGameInstance::Shutdown()
{
	UnregisterConsoleCommands();
	UE_LOG(LogTemp, Log, TEXT("MFGameInstance Shutdown"));
	Super::Shutdown();
}

void UMFGameInstance::RegisterConsoleCommands()
{
	CC_CollectEvidence = MakeUnique<FAutoConsoleCommandWithWorldAndArgs>(
		TEXT("MF.CollectEvidence"),
		TEXT("MF.CollectEvidence <EvidenceID>"),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda(
			[this](const TArray<FString>& Args, UWorld* World)
			{
				if (UMFGameManager* GM = GetGameManager())
				{
					GM->Cmd_CollectEvidence(Args);
				}
			}
		)
	);

	CC_Save = MakeUnique<FAutoConsoleCommandWithWorldAndArgs>(
		TEXT("MF.Save"),
		TEXT("MF.Save <SlotName>"),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda(
			[this](const TArray<FString>& Args, UWorld* World)
			{
				const FString Slot = (Args.Num()>=1)? Args[0] : TEXT("TestSlot");
				if (UMFGameManager* GM = GetGameManager()) { GM->Save(Slot); }
			}
		)
	);

	CC_Load = MakeUnique<FAutoConsoleCommandWithWorldAndArgs>(
		TEXT("MF.Load"),
		TEXT("MF.Load <SlotName>"),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda(
			[this](const TArray<FString>& Args, UWorld* World)
			{
				const FString Slot = (Args.Num()>=1)? Args[0] : TEXT("TestSlot");
				if (UMFGameManager* GM = GetGameManager()) { GM->Load(Slot); }
			}
		)
	);
}

void UMFGameInstance::UnregisterConsoleCommands()
{
	CC_CollectEvidence.Reset();
	CC_Save.Reset();
	CC_Load.Reset();
}

class UMFGameManager* UMFGameInstance::GetGameManager() const
{
	return GetSubsystem<UMFGameManager>();
}


