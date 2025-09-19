// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/PawnCombatComponent.h"
#include "Item/Weapons/WeaponBase.h"
#include "DebugHelper.h"
#include "Components/BoxComponent.h"


void UPawnCombatComponent::RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister, AWeaponBase* InWeaponToRegister,
                                                 bool bRegisterAsEquippedWeapon)
{
	checkf(!CharacterCarriedWeaponMap.Contains(InWeaponTagToRegister), TEXT("A named named %s has already been added as carried weapon"),*InWeaponTagToRegister.ToString());
	check(InWeaponToRegister);

	CharacterCarriedWeaponMap.Emplace(InWeaponTagToRegister, InWeaponToRegister);

	InWeaponToRegister->OnWeaponHitTarget.BindUObject(this, &ThisClass::OnHitTargetActor);
	InWeaponToRegister->OnWeaponPulledFromTarget.BindUObject(this, &ThisClass::OnWeaponPulledFromTargetActor);
	
	if(bRegisterAsEquippedWeapon)
	{
		Debug::Print(FString::Printf(TEXT("CurrentEquippedWeaponTag is set to %s"), *InWeaponTagToRegister.ToString()));
		CurrentEquippedWeaponTag = InWeaponTagToRegister;
	}
	const FString WeaponString = FString::Printf(TEXT("A Wepaon named : %s  has been registered using the tag %s "), *InWeaponToRegister->GetName(), *InWeaponTagToRegister.ToString());
	Debug::Print(WeaponString);
}

AWeaponBase* UPawnCombatComponent::GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTagToGet) const
{
	if (CharacterCarriedWeaponMap.Contains(InWeaponTagToGet))//if InWeaponTagToGet is in CharacterCarriedWeaponMap,
	{
		Debug::Print(TEXT("Enemy weapon has been successfully registered!"));
		//if <FGameplayTag, AWeaponBase*> CharacterCarriedWeaponMap has InweaponTagToGet(Key) -> return the Value (AWeaponBase* = FoundWeapon)
		if (AWeaponBase* const* FoundWeapon = CharacterCarriedWeaponMap.Find(InWeaponTagToGet))
		{
			return *FoundWeapon;
		}
	}
	else
	{
		Debug::Print(TEXT("Failed to register enemy weapon!"));
	}
	return nullptr;
}

AWeaponBase* UPawnCombatComponent::GetCharacterCurrentEquippedWeapon() const
{
	if (!CurrentEquippedWeaponTag.IsValid())
	{
		Debug::Print(TEXT("CurrentEquippedWeaponTag is not valid"), FColor::Red);
		return nullptr;
	}
    
	Debug::Print(FString::Printf(TEXT("CurrentEquippedWeaponTag: %s"), *CurrentEquippedWeaponTag.ToString()), FColor::Green);

	AWeaponBase* FoundWeapon = GetCharacterCarriedWeaponByTag(CurrentEquippedWeaponTag);
	if (!FoundWeapon)
	{
		Debug::Print(TEXT("GetCharacterCarriedWeaponByTag returned nullptr"), FColor::Red);
	}
	else
	{
		Debug::Print(FString::Printf(TEXT("Found weapon: %s"), *FoundWeapon->GetName()), FColor::Blue);
	}
    
	return FoundWeapon;
}


void UPawnCombatComponent::ToggleWeaponCollision(bool bShoudlEnable, EToggleDamageType ToggleDamageType)
{
	if(ToggleDamageType == EToggleDamageType::CurrentEquippedWeapon)
	{
		Debug::Print(FString::Printf(TEXT("EToggleDamageType: %d"), static_cast<int32>(ToggleDamageType)));

		AWeaponBase* WeaponToToggle = GetCharacterCurrentEquippedWeapon();
		if(WeaponToToggle)
		{
			check(WeaponToToggle);	
		}
		else
		{
			Debug::Print(TEXT("WeaponToToggle is nullptr!"), FColor::Red);
		}
		
		if(bShoudlEnable)
		{
			WeaponToToggle->GetWeaponCollisionBox()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
			Debug::Print(WeaponToToggle->GetName()+TEXT(" Collision Enabled"), FColor::Blue);
			
		}
		else
		{
			WeaponToToggle->GetWeaponCollisionBox()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Debug::Print(WeaponToToggle->GetName()+TEXT(" Collision Disabled"), FColor::Blue);

			OverlappedActors.Empty();
		}
	}
	//TODO: Handle body Collisoin boxes
}

void UPawnCombatComponent::OnHitTargetActor(AActor* HitActor)
{
	
}

void UPawnCombatComponent::OnWeaponPulledFromTargetActor(AActor* InteractedActor)
{
	
}
