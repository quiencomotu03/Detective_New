// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/Pawn/TestPawn.h"
#include "GameFramework/CharacterMovementComponent.h"


// Sets default values
ATestPawn::ATestPawn()
{
 	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* SceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = SceneComponent;
	
	MovementComponent = CreateDefaultSubobject<UCharacterMovementComponent>(TEXT("MovementComponent"));
    
	if (MovementComponent)
	{
		MovementComponent->UpdatedComponent = RootComponent;
	}
	
}

void ATestPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

void ATestPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATestPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

