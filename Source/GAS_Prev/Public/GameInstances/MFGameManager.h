// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MFGameManager.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEvidenceCollected, FName, EvidenceID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPuzzleCompleted, FName, PuzzleID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChapterChanged, int32, NewChapter);

UCLASS()
class GAS_PREV_API UMFGameManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// === 증거 수집 ===
	UFUNCTION(BlueprintCallable, Category="MF|Evidence")
	void CollectEvidence(FName EvidenceID);

	UFUNCTION(BlueprintCallable, Category="MF|Evidence")
	bool HasEvidence(FName EvidenceID) const;

	UFUNCTION(BlueprintCallable, Category="MF|Evidence")
	int32 GetEvidenceCount() const;

	// === 저장/로드 ===
	bool Save(const FString& SlotName);
	bool Load(const FString& SlotName);

	// 콘솔 명령용(테스트 편의)
	void Cmd_CollectEvidence(const TArray<FString>& Args);

	/*
	// ========================================
    // 증거 시스템
    // ========================================
    UFUNCTION(BlueprintCallable, Category = "Evidence")
    bool CollectEvidence(FName EvidenceID);

    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Evidence")
    bool HasEvidence(FName EvidenceID) const;

    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Evidence")
    bool GetEvidenceData(FName EvidenceID, FEvidenceData& OutData) const;

    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Evidence")
    TArray<FName> GetCollectedEvidenceIDs() const { return CollectedEvidences.Array(); }

    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Evidence")
    int32 GetEvidenceCount() const { return CollectedEvidences.Num(); }

    // ========================================
    // 퍼즐 시스템
    // ========================================
    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    bool StartPuzzle(FName PuzzleID);

    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    bool CheckPuzzleAnswer(FName PuzzleID, const FString& Answer);

    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    void CompletePuzzle(FName PuzzleID);

    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Puzzle")
    bool IsPuzzleCompleted(FName PuzzleID) const;

    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Puzzle")
    TArray<FName> GetCompletedPuzzleIDs() const { return CompletedPuzzles.Array(); }

    // ========================================
    // 대화 시스템
    // ========================================
    UFUNCTION(BlueprintCallable, Category = "Dialogue")
    bool StartDialogue(FName StartNodeID);

    UFUNCTION(BlueprintCallable, Category = "Dialogue")
    bool ProgressDialogue(FName NextNodeID);

    UFUNCTION(BlueprintCallable, Category = "Dialogue")
    void EndDialogue();

    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Dialogue")
    bool IsDialogueActive() const { return bIsDialogueActive; }

    // ========================================
    // 진행도
    // ========================================
    UFUNCTION(BlueprintCallable, Category = "Progress")
    void SetCurrentChapter(int32 ChapterID);

    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Progress")
    int32 GetCurrentChapter() const { return CurrentChapter; }

    UFUNCTION(BlueprintCallable, Category = "Progress")
    void ReachEnding(FName EndingID);

    UFUNCTION(BlueprintCallable, Category = "Progress")
    void ResetAllProgress();

    // 저장 데이터 로드
    void LoadFromSaveData(const TSet<FName>& Evidences, const TSet<FName>& Puzzles, int32 Chapter);

    // 델리게이트
    UPROPERTY(BlueprintAssignable, Category = "Events")
    FOnEvidenceCollected OnEvidenceCollected;

    UPROPERTY(BlueprintAssignable, Category = "Events")
    FOnPuzzleCompleted OnPuzzleCompleted;

    UPROPERTY(BlueprintAssignable, Category = "Events")
    FOnChapterChanged OnChapterChanged;*/

protected:
    // DataTables
    UPROPERTY()
    UDataTable* EvidenceDataTable;

    UPROPERTY()
    UDataTable* PuzzleDataTable;

    UPROPERTY()
    UDataTable* DialogueDataTable;

    // 진행 상태
    UPROPERTY()
    TArray<FName> CollectedEvidence;

    UPROPERTY()
    TSet<FName> CompletedPuzzles;

    UPROPERTY()
    int32 CurrentChapter;

    UPROPERTY()
    FName CurrentDialogueNode;

    UPROPERTY()
    bool bIsDialogueActive;

    UPROPERTY()
    TArray<FName> ReachedEndings;

private:
	UFUNCTION()
	void LoadDataTables();

public:
	// 접근기
	const TArray<FName>& GetEvidenceArray() const { return CollectedEvidence; }
	void SetEvidenceArray(const TArray<FName>& In);

	/*
    FEvidenceData* GetEvidenceDataInternal(FName EvidenceID) const;
    FPuzzleData* GetPuzzleDataInternal(FName PuzzleID) const;
    FDialogueData* GetDialogueDataInternal(FName NodeID) const;*/
	

	
};
