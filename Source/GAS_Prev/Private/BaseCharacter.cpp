// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseCharacter.h"
#include "MainAttributeSet.h"
#include "AbilitySystem/MainAbilitySystemComponent.h"

// Sets default values
ABaseCharacter::ABaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	GetMesh()->bReceivesDecals=false;

	MainAbilitySystemComponent = CreateDefaultSubobject<UMainAbilitySystemComponent>(TEXT("MainAbilitySystemComponent"));
	MainAttributeSet = CreateDefaultSubobject<UMainAttributeSet>(TEXT("MainAttributeSet"));
	
}

UAbilitySystemComponent* ABaseCharacter::GetAbilitySystemComponent() const
{
	return MainAbilitySystemComponent;
}

UPawnUIComponent* ABaseCharacter::GetPawnUIComponent() const
{
    return nullptr;
}


void ABaseCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (MainAbilitySystemComponent)
	{
		MainAbilitySystemComponent->InitAbilityActorInfo(this, this);
		//실행 중 조건 확인->실패시 메세지 출력(development환경에서는 코드 중단되지 않음//Debug시 중단됨)
		ensureMsgf(!CharacterStartUpData.IsNull(), TEXT("Forget to Assign Start up Data to %s"), *GetName());
	}
	
}

UPawnCombatComponent* ABaseCharacter::GetPawnCombatComponent() const
{
	return nullptr;
}



