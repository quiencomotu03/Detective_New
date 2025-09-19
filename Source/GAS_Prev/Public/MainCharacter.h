#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h" // ABaseCharacter 정의
#include "Camera/CameraComponent.h" // UCameraComponent 정의
#include "Components/DetectiveCombatComponent.h"
#include "GameplayTagContainer.h"
#include "GameFramework/SpringArmComponent.h" // USpringArmComponent 정의
#include "MainCharacter.generated.h"


class UMainDataAsset_InputConfig;
struct FInputActionValue;
class UPawnUIComponent;
class UDetectiveUIComponent;
/**
 * MainCharacter 클래스 - 플레이어 캐릭터
 */
UCLASS()
class AMainCharacter : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AMainCharacter();

	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;
	//~ Begin IPawnCombatInterface.
	virtual void PossessedBy(AController* NewController) override;
	//~ End IPawnCombatInterface

	//~ Begin IPawnUIInterface Interface.
	virtual UPawnUIComponent* GetPawnUIComponent() const override;
	virtual UDetectiveUIComponent* GetDetectiveUIComponent() const override;
	//~ End IPawnUIInterface Interface
	
	void HandleCameraCollision(float DeltaTime);
	virtual void Tick(float DeltaTime) override;
	
protected:
	virtual void BeginPlay() override;
	void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	

private:

#pragma region Components

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> CameraComp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UDetectiveCombatComponent> DetectiveCombatComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	UDetectiveUIComponent* DetectiveUIComponent;
	
#pragma endregion Components

#pragma region MovementComponent

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData", meta = (AllowPrivateAccess = "true"))
	UMainDataAsset_InputConfig* InputConfigDataAsset;

	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_Look(const FInputActionValue& InputActionValue);
	void Input_Jump();
	void Input_AbilityInputPressed(FGameplayTag InInputTag);
	void Input_AbilityInputReleased(FGameplayTag InInputTag);
	
#pragma region MovementComponent

public:
	FORCEINLINE UDetectiveCombatComponent* GetDetectiveCombat() const { return DetectiveCombatComponent; }
};
