// Fill out your copyright notice in the Description page of Project Settings.


#include "GameInstances/MFGameManager.h"
#include "Kismet/GameplayStatics.h"
#include "GameInstances/MFSaveGame.h"

void UMFGameManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	CurrentChapter =0;
	bIsDialogueActive = false;

	LoadDataTables();
	UE_LOG(LogTemp, Warning, TEXT("MFGameManager Initialized"));
}

void UMFGameManager::Deinitialize()
{
	UE_LOG(LogTemp, Log, TEXT("MFGameManager Deinitialized"));
	Super::Deinitialize();
}

void UMFGameManager::CollectEvidence(FName EvidenceID)
{
	if(!EvidenceID.IsNone() && !CollectedEvidence.Contains(EvidenceID))
	{
		CollectedEvidence.Add(EvidenceID);
		UE_LOG(LogTemp, Warning, TEXT("Evidence collected: %s (Count=%d)"), *EvidenceID.ToString(), CollectedEvidence.Num());
	}
}

bool UMFGameManager::HasEvidence(FName EvidenceID) const
{
	return CollectedEvidence.Contains(EvidenceID);
}

int32 UMFGameManager::GetEvidenceCount() const
{
	return CollectedEvidence.Num();
}

bool UMFGameManager::Save(const FString& SlotName)
{
	UMFSaveGame* SaveObj = Cast<UMFSaveGame>(UGameplayStatics::CreateSaveGameObject((UMFGameManager::StaticClass())));
	if(!SaveObj) UE_LOG(LogTemp, Warning, TEXT("CreateSaveGame FAILED"));

	SaveObj->CollectedEvidenceIDs = CollectedEvidence;
	const bool bOk = UGameplayStatics::SaveGameToSlot(SaveObj, SlotName, 0);
	UE_LOG(LogTemp, Warning, TEXT("SaveGameToSlot: %s ->%s"), *SlotName, bOk ? TEXT("OK") : TEXT("Failed"));
	return bOk;
}

bool UMFGameManager::Load(const FString& SlotName)
{
	if(!UGameplayStatics::DoesSaveGameExist(SlotName,0))
	{
		UE_LOG(LogTemp, Warning, TEXT("LoadSaveGame FAILED to find (%s)"),*SlotName);
		return false;
	}
	UMFSaveGame* SaveObj = Cast<UMFSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
	if(!SaveObj) UE_LOG(LogTemp, Warning, TEXT("LoadGameFromSlot Null"));

	CollectedEvidence = SaveObj->CollectedEvidenceIDs;
	UE_LOG(LogTemp, Warning, TEXT("Loaded slot %s (Evidence=%d)"), *SlotName, CollectedEvidence.Num());
	return true;
}

void UMFGameManager::Cmd_CollectEvidence(const TArray<FString>& Args)
{
	if (Args.Num() >= 1)
	{
		const FName EvidenceID(*Args[0]);

		// 1) 우리가 만든 헬퍼 사용 (권장)
		CollectEvidence(EvidenceID);

		// 2) 직접 추가하고 싶다면 (중복 방지 포함)
		// if (!CollectedEvidence.Contains(EvidenceID))
		// {
		//     CollectedEvidence.Add(EvidenceID);
		//     LOG_OK("Evidence collected: %s (Count=%d)",
		//         *EvidenceID.ToString(), CollectedEvidence.Num());
		// }
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Usage: MF.CollectEvidence <EvidenceID>"));
	}
}

void UMFGameManager::LoadDataTables()
{
	
}




