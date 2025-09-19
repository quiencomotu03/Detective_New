
#pragma once

#include "CoreMinimal.h"
#include "DetectiveStructTypes.h"
#include "DataAssets/DataAsset_StartupDataBase.h"
#include "DataAsset_DetectiveStartupData.generated.h"


/**
 * 
 */
UCLASS()
class GAS_PREV_API UDataAsset_DetectiveStartupData : public UDataAsset_StartupDataBase
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(class UMainAbilitySystemComponent* InASCToGive, int32 ApplyLevel) override;

private:
	UPROPERTY(EditDefaultsOnly, Category ="StartUpData", meta = (TitleProperty = "InputTag"))
	TArray<FDetectiveAbilitySet> DetectiveStartUpAbilities;
	
};
