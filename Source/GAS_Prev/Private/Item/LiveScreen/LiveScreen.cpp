// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/LiveScreen/LiveScreen.h"

#include "Components/WidgetComponent.h"

// Sets default values
ALiveScreen::ALiveScreen()
{
 	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(GetRootComponent());
	WidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget"));
	SetRootComponent(Mesh);
	
}


void ALiveScreen::BeginPlay()
{
	Super::BeginPlay();
	
}


void ALiveScreen::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

