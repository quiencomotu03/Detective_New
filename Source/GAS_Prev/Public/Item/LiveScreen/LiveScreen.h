// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LiveScreen.generated.h"

class UStaticMeshComponent;
class UWidgetComponent;

UCLASS()
class GAS_PREV_API ALiveScreen : public AActor
{
	GENERATED_BODY()
	
public:	

	ALiveScreen();
	virtual void Tick(float DeltaTime) override;
protected:

	virtual void BeginPlay() override;

private:	

	
#pragma region UI

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))	
	UWidgetComponent* WidgetComp;
	
#pragma endregion

};
