// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/Weapons/MainDetectiveWeapon.h"

void AMainDetectiveWeapon::AssignGrantedAbilitySpecHandles(const TArray<FGameplayAbilitySpecHandle>& InSpecHandle)
{
	GrantedAbilitySpecHandles = InSpecHandle;
}

TArray<FGameplayAbilitySpecHandle> AMainDetectiveWeapon::GetGrantedAbilitySpecHandles() const
{
	return GrantedAbilitySpecHandles;
}


