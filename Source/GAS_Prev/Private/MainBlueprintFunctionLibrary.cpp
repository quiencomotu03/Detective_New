// Fill out your copyright notice in the Description page of Project Settings.


#include "MainBlueprintFunctionLibrary.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GenericTeamAgentInterface.h"
#include "AbilitySystem/MainAbilitySystemComponent.h"
#include "Interfaces/PawnCombatInterface.h"

UMainAbilitySystemComponent* UMainBlueprintFunctionLibrary::NativeGetDetectiveASCFromActor(AActor* InActor)
{
	check(InActor);
	return CastChecked<UMainAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(InActor));
}

void UMainBlueprintFunctionLibrary::AddGameplayTagToActorIfNone(AActor* InActor, FGameplayTag TagToAdd)
{
	// 입력된 Actor가 유효한지 확인
	if (!InActor)
	{
		UE_LOG(LogTemp, Error, TEXT("AddGameplayTagToActorIfNone failed: InActor is null"));
		return;
	}

	// Ability System Component(ASC) 가져오기
	UMainAbilitySystemComponent* ASC = NativeGetDetectiveASCFromActor(InActor);

	// ASC가 유효하지 않을 경우 로그 출력 및 함수 종료
	if (!ASC)
	{
		UE_LOG(LogTemp, Error, TEXT("AddGameplayTagToActorIfNone failed: Could not find AbilitySystemComponent on Actor: %s"), *InActor->GetName());
		return;
	}

	// Actor에 이미 해당 Gameplay Tag가 있는지 확인
	if (ASC->HasMatchingGameplayTag(TagToAdd))
	{
		UE_LOG(LogTemp, Log, TEXT("Actor %s already has GameplayTag: %s"), *InActor->GetName(), *TagToAdd.ToString());
		return;
	}

	// Gameplay Tag 추가
	ASC->AddLooseGameplayTag(TagToAdd);

	// 로그 출력
	UE_LOG(LogTemp, Warning, TEXT("Added GameplayTag: %s to Actor: %s"), *TagToAdd.ToString(), *InActor->GetName());
}

void UMainBlueprintFunctionLibrary::RemoveGameplayFromActorIfFound(AActor* InActor, FGameplayTag TagToRemove)
{
	UMainAbilitySystemComponent* ASC = NativeGetDetectiveASCFromActor(InActor);
	if (ASC->HasMatchingGameplayTag(TagToRemove))
	{
		ASC->RemoveLooseGameplayTag(TagToRemove);
	}
}

bool UMainBlueprintFunctionLibrary::NativeDoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck)
{
	UMainAbilitySystemComponent* ASC = NativeGetDetectiveASCFromActor(InActor);
	return ASC-> HasMatchingGameplayTag(TagToCheck);
}

void UMainBlueprintFunctionLibrary::BP_DoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck,
                                                        EDetectiveConfirmType& OutConfirmType)
{
	OutConfirmType = NativeDoesActorHaveTag(InActor, TagToCheck)? EDetectiveConfirmType::Yes : EDetectiveConfirmType::No;
}

UPawnCombatComponent* UMainBlueprintFunctionLibrary::NativeGetPawnCombatComponentFromActor(AActor* InActor)
{
	check(InActor);
	if(IPawnCombatInterface* PawnCombatInterface = Cast<IPawnCombatInterface>(InActor))
	{
		return PawnCombatInterface->GetPawnCombatComponent();
	}
	return  nullptr;
}

UPawnCombatComponent* UMainBlueprintFunctionLibrary::BP_GetPawnCombatComponentFromActor(AActor* InActor,
	EDetectiveValidType& OutValidType)
{
	UPawnCombatComponent* CombatComponent = NativeGetPawnCombatComponentFromActor(InActor);
	OutValidType = CombatComponent?EDetectiveValidType::Valid:EDetectiveValidType::Invalid;
	return CombatComponent;
}

bool UMainBlueprintFunctionLibrary::IsTargetPawnHostile(APawn* QueryPawn, APawn* TargetPawn)
{
	check(QueryPawn&&TargetPawn);

	IGenericTeamAgentInterface* QueryTeamAgent = Cast<IGenericTeamAgentInterface>(QueryPawn->GetController());
	IGenericTeamAgentInterface* TargetTeamAgent = Cast<IGenericTeamAgentInterface>(TargetPawn->GetController());

	if(QueryTeamAgent && TargetTeamAgent)
	{
		return QueryTeamAgent->GetGenericTeamId() != TargetTeamAgent->GetGenericTeamId();
	}
	return false;
}
