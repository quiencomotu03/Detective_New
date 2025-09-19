// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/Weapons/WeaponBase.h"

#include "DebugHelper.h"
#include "MainBlueprintFunctionLibrary.h"
#include "Components/BoxComponent.h"


AWeaponBase::AWeaponBase()
{
 	PrimaryActorTick.bCanEverTick = false;
	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	SetRootComponent(WeaponMesh);

	WeaponCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponCollisionBox"));
	WeaponCollisionBox->SetupAttachment(GetRootComponent());
	WeaponCollisionBox->SetBoxExtent(FVector(20.f, 20.f, 20.f));
	WeaponCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
}


void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	WeaponCollisionBox->OnComponentBeginOverlap.AddUniqueDynamic(this, &ThisClass::OnCollisionBoxBeginOverlap);
	WeaponCollisionBox->OnComponentEndOverlap.AddUniqueDynamic(this, &ThisClass::OnCollisionBoxEndOverlap);
}

void AWeaponBase::OnCollisionBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	APawn* WeaponOwningPawn = GetInstigator<APawn>();
	checkf(WeaponOwningPawn, TEXT("Forgot To Asssign an instigator as the owning pawn for the Weapon:%s"), *GetName());
	if(APawn* HitPawn = Cast<APawn>(OtherActor))
	{
		if (UMainBlueprintFunctionLibrary::IsTargetPawnHostile(WeaponOwningPawn, HitPawn))
		{
			//Debug::Print(GetName()+TEXT("begin overlap with ")+HitPawn->GetName(), FColor::Red);
			OnWeaponHitTarget.ExecuteIfBound(OtherActor);
		}
		//TODO::Implement Hit chekc fo enemy Characters
	}
}

void AWeaponBase::OnCollisionBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                           UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	APawn* WeaponOwningPawn = GetInstigator<APawn>();
	checkf(WeaponOwningPawn, TEXT("Forgot To Asssign an instigator as the owning pawn for the Weapon:%s"), *GetName());
	if(APawn* HitPawn = Cast<APawn>(OtherActor))
	{
		if (UMainBlueprintFunctionLibrary::IsTargetPawnHostile(WeaponOwningPawn, HitPawn))
		{
			//Debug::Print(GetName() + TEXT(" end overlap with ") + HitPawn->GetName(),FColor::Red);
			OnWeaponPulledFromTarget.ExecuteIfBound(OtherActor);
		}
		//TODO: Implement hit check for enemy
	}
}

