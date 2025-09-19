// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MainGameInstanceSubsystem.generated.h"

/**
 * GameInstanceSubsystem for managing language settings.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLanguageChanged);

UCLASS(Blueprintable, BlueprintType)
class GAS_PREV_API UMainGameInstanceSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()



public:
	UFUNCTION(BlueprintPure, Category = "Language")
	FString GetLanguage() const {return SelectedLanguage;}

	UFUNCTION(BlueprintCallable, Category = "Subsystem")
	static UMainGameInstanceSubsystem* GetMainGameInstanceSubsystem(UObject* WorldContextObject);
	
	UFUNCTION(BlueprintCallable, Category = "Language")
	void SetLanguage(FString NewLanguage);

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Language")
	FString SelectedLanguage = "KR";

	UPROPERTY(BlueprintAssignable, Category="Language")
	FOnLanguageChanged OnLanguageChanged;
};
