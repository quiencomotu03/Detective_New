// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/DetectiveWidgetBase.h"

#include "Components/UI/DetectiveUIComponent.h"
#include "Interfaces/PawnUIInterface.h"

void UDetectiveWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	UE_LOG(LogTemp, Warning, TEXT("NativeOnInitialized Called for Widget: %s, Owner: %s"),
	*GetNameSafe(this), *GetNameSafe(GetOwningPlayerPawn()));
	if(bIsInitialized) return;
	bIsInitialized = true;
	if(IPawnUIInterface* PawnUIInterface = Cast<IPawnUIInterface>(GetOwningPlayerPawn()))
	{
		if (UDetectiveUIComponent* DetectiveUIComponent = PawnUIInterface->GetDetectiveUIComponent())
		{
			UE_LOG(LogTemp, Warning, TEXT("DetectiveUIComponent Found: %s"), *DetectiveUIComponent->GetName());
			BP_OnOwningDetectiveUIComponentInitialized(DetectiveUIComponent);
		}
	}
}

void UDetectiveWidgetBase::InitEnemyCreatedWidget(AActor* OwningEnemyActor)
{
	if(IPawnUIInterface* PawnUIInterface = Cast<IPawnUIInterface>(OwningEnemyActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("InitEnemyCreatedWidget Called for %s"), *OwningEnemyActor->GetName());
		UEnemyUIComponent* EnemyUIComponent = PawnUIInterface->GetEnemyUIComponent();
		checkf(EnemyUIComponent, TEXT("Failed to extrac an EnemyUIComponent from %s"), *OwningEnemyActor->GetActorNameOrLabel());
		BP_OnOwningEnemyUIComponentInitialized(EnemyUIComponent);
	}
}
