// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "Interfaces/PawnCombatInterface.h"
#include "Interfaces/PawnUIInterface.h"
#include "BaseCharacter.generated.h"

class UMainAbilitySystemComponent;
class UMainAttributeSet;
class UDataAsset_StartupDataBase;
class UPawnUIComponent;

UCLASS()

class GAS_PREV_API ABaseCharacter : public ACharacter, public IAbilitySystemInterface, public IPawnCombatInterface, public IPawnUIInterface
{
	GENERATED_BODY()

public:
	
	ABaseCharacter();

	//~Begin IAbilitySystemInterface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//~end IAbilitySystemInterface

	virtual UPawnUIComponent* GetPawnUIComponent() const override;

protected:

	//~ Begin APawn Interface.
	virtual void PossessedBy(AController* NewController) override;
	//~ End APawn Interface

	//~Begin APawnCombatComponent Interface
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;
	//end APawnCombatComponent Interface
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category ="AbilitySystem")
	TObjectPtr<UMainAbilitySystemComponent> MainAbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category ="AbilitySystem")
	TObjectPtr<UMainAttributeSet> MainAttributeSet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category ="CharacterData")
	TSoftObjectPtr<UDataAsset_StartupDataBase> CharacterStartUpData;
	
public:	
	
	FORCEINLINE UMainAbilitySystemComponent* GetMainAbilitySystemComponent() const{return MainAbilitySystemComponent;}
	FORCEINLINE UMainAttributeSet* GetMainAttributeSet() const{return MainAttributeSet;}
	
};
