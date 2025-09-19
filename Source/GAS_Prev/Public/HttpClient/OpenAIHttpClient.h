// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/IHttpRequest.h"
#include "OpenAIHttpClient.generated.h"

class UPointLightComponent;
class USpotLightComponent;


UENUM(BlueprintType)
enum class ELevelName : uint8
{
	EFirstLevel = 0,
	ESecondLevel = 1,
	EThirdLevel = 2,
	EUnknown = 255 
};

USTRUCT(BlueprintType)
struct FLevelInfo
{

	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ELevelName LevelEnum;

	//TMap으로 처리하여 주석처리 , TArray사용시 사용가능
	//UPROPERTY(EditAnywhere, BlueprintReadWrite)
	//FString LevelName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf< class UUserWidget> LevelWidget;

	FLevelInfo() : LevelEnum(ELevelName::EFirstLevel),
	 LevelWidget(nullptr) {}
	
};

USTRUCT(BlueprintType)
struct FLightData
{
	GENERATED_BODY()

	UPROPERTY()
	UPointLightComponent* PointLight;

	UPROPERTY()
	USpotLightComponent* SpotLight;

	FLightData() : PointLight(nullptr), SpotLight(nullptr) {}
};



UCLASS()
class GAS_PREV_API AOpenAIHttpClient : public AActor
{
	GENERATED_BODY()
	
public:	

	AOpenAIHttpClient();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "OpenAIHttpClient")
	void SendRequestToNPC(const FString& Message, const FString& NPC_ID);
	
	UFUNCTION(BlueprintCallable, Category = "HTTP")
	void HandleHttpResponse(const FString& ResponseContent);
	bool InitializeGlobalLights(const FString& RoomName);

	UFUNCTION(BlueprintImplementableEvent, Category = "HTTP")
	void OnReplyReceived(const FString& ReplyMessage);

	UFUNCTION(BlueprintImplementableEvent, Category = "Light")
	void OnToggleLights();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Map")
	void ShowMap();

	UFUNCTION(BlueprintImplementableEvent, Category = "Map")
	void PostProcess();

	UFUNCTION(BlueprintPure, Category = "Map")
	bool FindWall(FVector& OutWallNormal, bool& bHitUpper, bool& bHitLower, float MinTraceLength=50.f, float MaxTrace=300.f)const;

	UPROPERTY()
	TArray<FLightData> GlobalLights;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level Info")
	ELevelName CurrentLevel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level Info")
	TMap<FString, FLevelInfo> LevelInfoMap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Light Control")
	FString GlobalRoomName;
	
private:	
	
	void OnResponseReceived(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bSucceeded);

	UPROPERTY()
	FString ServerUrl;
};
