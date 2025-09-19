// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/EnemyCombatComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "DebugHelper.h"
#include "GameplayCueNotifyTypes.h"
#include "MainGameplayTags.h"
#include "Abilities/GameplayAbilityTypes.h"

void UEnemyCombatComponent::OnHitTargetActor(AActor* HitActor)
{
	if(HitActor)
	{
		Debug::Print(GetOwningPawn()->GetActorNameOrLabel() + TEXT("is hitting") + HitActor->GetActorNameOrLabel());
	}

	if(OverlappedActors.Contains(HitActor))
	{
		return;
	}

	OverlappedActors.AddUnique(HitActor);
	//Todo:Implement block check
	bool bIsValidBlock = false;
	const bool bIsPlayerBlocking = false;
	const bool bIsMyAttackUnblockable = false;

	if(bIsPlayerBlocking && !bIsMyAttackUnblockable)
	{
		//Todo: check if the block is valid
	}
	FGameplayEventData EventData;
	EventData.Instigator = GetOwningPawn();
	EventData.Target = HitActor;

	if(bIsValidBlock)
	{
		//TODO::Handle successful block
	}
	else
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			GetOwningPawn(),
			MainGameplayTags::Shared_Event_MeleeHit,
			EventData);
	}
}
