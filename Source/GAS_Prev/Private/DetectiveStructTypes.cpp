// Fill out your copyright notice in the Description page of Project Settings.


#include "DetectiveStructTypes.h"
#include "AbilitySystem/Abilities/MainGameplayAbility.h"

bool FDetectiveAbilitySet::IsValid() const
{
	return InputTag.IsValid() && AbilityToGrant;
}

