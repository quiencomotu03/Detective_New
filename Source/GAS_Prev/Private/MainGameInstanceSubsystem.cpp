// Fill out your copyright notice in the Description page of Project Settings.


#include "MainGameInstanceSubsystem.h"

UMainGameInstanceSubsystem* UMainGameInstanceSubsystem::GetMainGameInstanceSubsystem(UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObjectChecked(WorldContextObject))
	{
		if (UGameInstance* GameInstance = World->GetGameInstance())
		{
			return GameInstance->GetSubsystem<UMainGameInstanceSubsystem>();
		}
	}
	return nullptr;
}

void UMainGameInstanceSubsystem::SetLanguage(FString NewLanguage)
{
	//Only Trigger when the newLanguage != SelectedLanguage(Current)
	if (SelectedLanguage != NewLanguage)
	{
		SelectedLanguage = NewLanguage;
		OnLanguageChanged.Broadcast();
	}
}
