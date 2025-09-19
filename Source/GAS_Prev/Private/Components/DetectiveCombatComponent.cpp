// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/DetectiveCombatComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "DebugHelper.h"
#include "MainGameplayTags.h"
#include "Item/Weapons/MainDetectiveWeapon.h"

AMainDetectiveWeapon* UDetectiveCombatComponent::GetDetectiveCarriedWeaponByTag(FGameplayTag InWeaponTag) const
{
	return Cast<AMainDetectiveWeapon>(GetCharacterCarriedWeaponByTag(InWeaponTag));
}

AMainDetectiveWeapon* UDetectiveCombatComponent::GetDetectiveCurrentEquippedWeapon()
{
	return Cast<AMainDetectiveWeapon>(GetCharacterCurrentEquippedWeapon());
}

float UDetectiveCombatComponent::GetDetectiveCurrentEquippWeaponDamageAtLevel(float InLevel) const
{
	//return GetDetectiveCurrentEquippedWeapon()->DetectiveWeaponData.WeaponBaseDamage.GetValueAtLevel(InLevel);
	return 10.f;
	
}

void UDetectiveCombatComponent::OnHitTargetActor(AActor* HitActor)
{
	//Super::OnHitTargetActor(HitActor);
	//Debug::Print(GetOwningPawn()->GetActorNameOrLabel() + TEXT("'hit")+HitActor->GetActorNameOrLabel(), FColor::Green);
	if(OverlappedActors.Contains(HitActor))
	{
		return;
	}
	OverlappedActors.AddUnique(HitActor);
	FGameplayEventData Data;
	Data.Instigator = GetOwningPawn();
	Data.Target = HitActor;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
	GetOwningPawn(),
	MainGameplayTags::Shared_Event_MeleeHit,
	Data);

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		GetOwningPawn(),
		MainGameplayTags::Player_Event_HitPause,
		FGameplayEventData());
}

void UDetectiveCombatComponent::OnWeaponPulledFromTargetActor(AActor* InteractedActor)
{
	//Super::OnWeaponPulledFromTargetActor(InteractedActor);
	//Debug::Print(GetOwningPawn()->GetActorNameOrLabel() + TEXT("'s weapon pulled from ")+InteractedActor->GetActorNameOrLabel(), FColor::Red);
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		GetOwningPawn(),
		MainGameplayTags::Player_Event_HitPause,
		FGameplayEventData()
	);
	
}
