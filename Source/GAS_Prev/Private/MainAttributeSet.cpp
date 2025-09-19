// Fill out your copyright notice in the Description page of Project Settings.


#include "MainAttributeSet.h"
#include "MainBlueprintFunctionLibrary.h"
#include "GameplayEffectExtension.h"
#include "MainGameplayTags.h"
#include "Components/UI/PawnUIComponent.h"
#include "Components/UI/DetectiveUIComponent.h"
#include "Interfaces/PawnUIInterface.h"
#include "DebugHelper.h"

UMainAttributeSet::UMainAttributeSet()
{
	InitCurrentHealth(1.f);
	InitMaxHealth(1.f);
	InitCurrentRage(1.f);
	InitMaxRage(1.f);
	InitAttackPower(1.f);
	InitDefensePower(1.f);
}

void UMainAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	//Super::PostGameplayEffectExecute(Data);

	if(!CachedPawnUIInterface.IsValid())
	{
		CachedPawnUIInterface = TWeakInterfacePtr<IPawnUIInterface>(Data.Target.GetAvatarActor());
	}
	checkf(CachedPawnUIInterface.IsValid(), TEXT("%s did not implement IPawnUIInterface"), *Data.Target.GetAvatarActor()->GetActorNameOrLabel());
	UPawnUIComponent* PawnUIComponent = CachedPawnUIInterface->GetPawnUIComponent();

	checkf(PawnUIComponent, TEXT("Could not extract a pawnUiComponent from %s"), *Data.Target.GetAvatarActor()->GetActorNameOrLabel());
	
	if(Data.EvaluatedData.Attribute== GetCurrentHealthAttribute())
	{
		const float NewCurrentHealth = FMath::Clamp(GetCurrentHealth(), 0.f, GetMaxHealth());
		SetCurrentHealth(NewCurrentHealth);
		PawnUIComponent->OnCurrentHealthChanged.Broadcast(GetCurrentHealth()/GetMaxHealth());
	}
	if(Data.EvaluatedData.Attribute== GetCurrentRageAttribute())
	{
		const float NewCurrentRage = FMath::Clamp(GetCurrentRage(), 0.f, GetMaxRage());
		SetCurrentRage(NewCurrentRage);
		if (UDetectiveUIComponent* DetectiveUIComponent = CachedPawnUIInterface->GetDetectiveUIComponent())
		{
			DetectiveUIComponent->OnCurrentRageChanged.Broadcast(GetCurrentRage()/GetMaxRage());
		}
	}
	if (Data.EvaluatedData.Attribute ==GetDamageTakenAttribute())
	{
		const float OldHealth = GetCurrentHealth();
		const float DamageDone = GetDamageTaken();

		const float NewCurrentHealth = FMath::Clamp(OldHealth - DamageDone, 0.f, GetMaxHealth());
		SetCurrentHealth(NewCurrentHealth);

		const FString DebugString = FString::Printf(TEXT("Old health = %f, Damage Done : %f, New Current Health : %f"),
			OldHealth, DamageDone, NewCurrentHealth);
		//Debug::Print(DebugString, FColor::Green);


		//TODO::Notify the UI
		PawnUIComponent->OnCurrentHealthChanged.Broadcast(GetCurrentHealth()/GetMaxHealth());
		//TODO::Handle character death
		if (NewCurrentHealth  == 0.f)
		{
			//Debug::Print("Character is Dead", FColor::Red); // 디버그 출력

			// 태그 추가 전에 로그 출력
			//UE_LOG(LogTemp, Warning, TEXT("Attempting to add Dead tag to %s"), *Data.Target.GetAvatarActor()->GetName());

			// 태그 추가
			UMainBlueprintFunctionLibrary::AddGameplayTagToActorIfNone(Data.Target.GetAvatarActor(), MainGameplayTags::Shared_Status_Dead);

			// 태그 추가 후에 로그 출력
			//UE_LOG(LogTemp, Warning, TEXT("Dead tag addition process completed for %s"), *Data.Target.GetAvatarActor()->GetName());

		}
		
	}
}
