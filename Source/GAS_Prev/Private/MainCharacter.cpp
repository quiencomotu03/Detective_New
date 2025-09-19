#include "MainCharacter.h"
#include "DebugHelper.h"
#include "EnhancedInputSubsystems.h"
#include "MainDataAsset_InputConfig.h"
#include "MainGameplayTags.h"
#include "AbilitySystem/MainAbilitySystemComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/Input/MainEnhancedInputComponent.h"
#include "DataAssets/DataAsset_StartupDataBase.h"
#include "Components/DetectiveCombatComponent.h"
#include "Components/UI/DetectiveUIComponent.h"
#include "GameFramework/SpringArmComponent.h"

using namespace Debug;

AMainCharacter::AMainCharacter()
{
	// SpringArm 초기화 및 설정
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->TargetArmLength = 500.0f;
	SpringArm->SocketOffset = FVector(0.f, 55.f, 65.f);
	SpringArm->bUsePawnControlRotation = true;

	// CameraComp 초기화 및 설정
	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComp->SetupAttachment(GetMesh(), GetAttachParentSocketName()=FName("head"));
	CameraComp->bUsePawnControlRotation = true;

	// 캡슐 크기 초기화
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	// Pawn 회전 설정
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	// CharacterMovement 초기화
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = 400.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	DetectiveCombatComponent = CreateDefaultSubobject<UDetectiveCombatComponent>(TEXT("DetectiveCombatComponent"));
	DetectiveUIComponent = CreateDefaultSubobject<UDetectiveUIComponent>(TEXT("DetectiveUIComponent"));
}

UPawnCombatComponent* AMainCharacter::GetPawnCombatComponent() const
{
	return DetectiveCombatComponent;
	
}

void AMainCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	//if (MainAbilitySystemComponent && MainAttributeSet)
	//{
	//	const FString ASCText = FString::Printf(TEXT("Owner Actor :%s, AvatarActor :%s"), *MainAbilitySystemComponent.Get()->GetOwnerActor()->GetActorLabel(),
	//		*MainAbilitySystemComponent.Get()->GetAvatarActor()->GetActorLabel());
	//	Debug::Print(TEXT("Ability System component Valid ") + ASCText , FColor::Green);
	//	Debug::Print(TEXT("AttributeSet is Valid ") + ASCText , FColor::Green);
	//}

#if !UE_BUILD_SHIPPING// Shipping 빌드가 아닐 때(디버그, 개발용 빌드)
	if (MainAbilitySystemComponent)
	{
		//UE_LOG(LogTemp, Warning, TEXT("MainAbilitySystemComponent is valid in AMainCharacter."));
	}
	else
	{
		//UE_LOG(LogTemp, Error, TEXT("MainAbilitySystemComponent is null in AMainCharacter."));
	}
	
	if (CharacterStartUpData.IsNull())
	{
		//UE_LOG(LogTemp, Error, TEXT("CharacterStartUpData is null in PossessedBy."));
	}
	else
	{
		// CharacterStartUpData를 동기적으로 로드
		UDataAsset_StartupDataBase* LoadedData = CharacterStartUpData.LoadSynchronous();
		if (LoadedData)
		{
			//UE_LOG(LogTemp, Warning, TEXT("CharacterStartUpData loaded successfully in PossessedBy."));
			UE_LOG(LogTemp, Warning, TEXT("CharacterStartUpData loaded successfully in PossessedBy."));
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to load CharacterStartUpData in PossessedBy."));
		}
	}
#endif

	// Shipping 빌드에서도 실행될 로직
	if (!CharacterStartUpData.IsNull())
	{
		if (UDataAsset_StartupDataBase* LoadedData = CharacterStartUpData.LoadSynchronous())
		{
			LoadedData->GiveToAbilitySystemComponent(MainAbilitySystemComponent);
		}
	}
	
}

UPawnUIComponent* AMainCharacter::GetPawnUIComponent() const
{
	return DetectiveUIComponent;
}

UDetectiveUIComponent* AMainCharacter::GetDetectiveUIComponent() const
{
	return DetectiveUIComponent;
}


void AMainCharacter::HandleCameraCollision(float DeltaTime)
{
	if (!SpringArm) return;

	FVector Start = SpringArm->GetComponentLocation();
	FVector End = CameraComp->GetComponentLocation();

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this); // 캐릭터 자신은 무시
	QueryParams.bTraceComplex = true;

	// Sphere Trace 수행
	bool bHit = GetWorld()->SweepSingleByChannel(
		HitResult,
		Start,
		End,
		FQuat::Identity,
		ECC_Camera,
		FCollisionShape::MakeSphere(10.0f), // 충돌 반경
		QueryParams
	);

	float TargetArmLength = SpringArm->TargetArmLength;

	if (bHit)
	{
		// 충돌 지점까지의 거리 계산
		float DistanceToImpact = FVector::Dist(Start, HitResult.ImpactPoint);
		TargetArmLength = FMath::Clamp(DistanceToImpact - 10.0f, 50.0f, SpringArm->TargetArmLength);
	}
	else
	{
		TargetArmLength = SpringArm->TargetArmLength;
	}

	// 부드럽게 보간
	float InterpSpeed = 10.0f;
	float NewArmLength = FMath::FInterpTo(SpringArm->TargetArmLength, TargetArmLength, DeltaTime, InterpSpeed);
	SpringArm->TargetArmLength = NewArmLength;

	// 디버그 용도로 충돌 트레이스 시각화
#if WITH_EDITOR
	DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 0.1f, 0, 1.0f);
	if (bHit)
	{
		DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 10.0f, 12, FColor::Red, false, 0.1f);
	}
#endif
}

void AMainCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	HandleCameraCollision(DeltaTime);
}

void AMainCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AMainCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	checkf(InputConfigDataAsset, TEXT("FORGET TO ASSIGN IT! InputConfigDataAsset is NOT VALID"));
	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	check(Subsystem);
	Subsystem->AddMappingContext(InputConfigDataAsset->DefaultInputMappingContext,0);
	UMainEnhancedInputComponent* MainInputComponent =
		CastChecked<UMainEnhancedInputComponent>(PlayerInputComponent);
	MainInputComponent->BindNativeInputAction(InputConfigDataAsset, MainGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
	MainInputComponent->BindNativeInputAction(InputConfigDataAsset, MainGameplayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ThisClass::Input_Look);
	MainInputComponent->BindNativeInputAction(InputConfigDataAsset, MainGameplayTags::InputTag_Jump, ETriggerEvent::Triggered, this, &ThisClass::Input_Jump);
	MainInputComponent->BindAbilityInputAction(InputConfigDataAsset, this, &ThisClass::Input_AbilityInputPressed, &ThisClass::Input_AbilityInputReleased);
	
}


void AMainCharacter::Input_Move(const FInputActionValue& InputActionValue)
{
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();
	const FRotator MovementRotation(0.f,Controller->GetControlRotation().Yaw,0.f);
	if (MovementVector.Y != 0.f)
	{
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);
		AddMovementInput(ForwardDirection,MovementVector.Y);
	}
	if (MovementVector.X != 0.f)
	{
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);
		AddMovementInput(RightDirection,MovementVector.X);
	}
}

void AMainCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();
	
	if (LookAxisVector.X != 0.f)
	{
		AddControllerYawInput(LookAxisVector.X);
	}
	if (LookAxisVector.Y != 0.f)
	{
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AMainCharacter::Input_Jump()
{
	Super::Jump();
}

void AMainCharacter::Input_AbilityInputPressed(FGameplayTag InInputTag)
{
	MainAbilitySystemComponent->OnAbilityInputPressed(InInputTag);
}

void AMainCharacter::Input_AbilityInputReleased(FGameplayTag InInputTag)
{
	MainAbilitySystemComponent->OnAbilityInputReleased(InInputTag);
}
