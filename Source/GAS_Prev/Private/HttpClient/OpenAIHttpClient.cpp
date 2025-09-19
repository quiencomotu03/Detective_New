// Fill out your copyright notice in the Description page of Project Settings.


#include "HttpClient/OpenAIHttpClient.h"
#include "HttpModule.h"
#include "Http.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Kismet/GameplayStatics.h"



// Sets default values
AOpenAIHttpClient::AOpenAIHttpClient()
{
 	
	PrimaryActorTick.bCanEverTick = false;
	// Flask 서버 URL 설정
	ServerUrl = TEXT("http://127.0.0.1:5000/npc");

	//LevelInfoMap.Add(TEXT("FirstLevel"), {ELevelName::EFirstLevel}, )

}

void AOpenAIHttpClient::BeginPlay()
{
	Super::BeginPlay();
	if(GlobalRoomName.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("Room name is empty"));
	}
	else
	{
		bool Lightvalid = InitializeGlobalLights(GlobalRoomName);
		if(Lightvalid == false)
		{
			UE_LOG(LogTemp, Error, TEXT("Room name is invalid"));
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Room name is valid"));
		}
	}
	
}

void AOpenAIHttpClient::SendRequestToNPC(const FString& Message, const FString& NPC_ID)
{
	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();

	//요청 헤더 설정
	Request->SetURL(ServerUrl);
	Request->SetVerb("POST");
	Request->SetHeader("Content-Type", "application/json");

	//JSON바디 생성
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject());
	// Flask가 기대하는 키 //message & npc_id received from WBP
	JsonObject->SetStringField(TEXT("message"), Message);
	JsonObject->SetStringField(TEXT("npc_id"), NPC_ID);

	FString RequestBody;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&RequestBody);
	FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);

	Request->SetContentAsString(RequestBody);
	UE_LOG(LogTemp, Display, TEXT("RequestBody = %s"), *RequestBody);

	//응답 처리 함수 OnResponseReceived 바인딩
	Request->OnProcessRequestComplete().BindUObject(this, &AOpenAIHttpClient::OnResponseReceived);
	// 요청 전송
	Request->ProcessRequest();
}

void AOpenAIHttpClient::HandleHttpResponse(const FString& ResponseContent)
{
	// 1. JSON 데이터를 파싱
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ResponseContent);

	if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
	{
		// 2. JSON에서 "reply" 필드 추출
		FString ReplyMessage;
		if (JsonObject->TryGetStringField(TEXT("reply"), ReplyMessage))
		{
			// 3. 로그에 출력 (디버깅용)
			UE_LOG(LogTemp, Display, TEXT("Parsed Reply: %s"), *ReplyMessage);
			//GEngine->AddOnScreenDebugMessage(-1, 20.0f, FColor::MakeRandomColor(), FString::Printf(TEXT("%s"), *ReplyMessage));
			// 4. Blueprint로 데이터를 전달하기 위한 함수 호출
			OnReplyReceived(ReplyMessage); // BlueprintImplementableEvent 함수 호출
			
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("JSON does not contain 'reply' field."));
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to parse JSON from ResponseContent."));
	} 
}

bool AOpenAIHttpClient::InitializeGlobalLights(const FString& RoomName)
{
	
	UE_LOG(LogTemp, Warning, TEXT("Initializing GlobalLights array."));
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName(*RoomName), FoundActors);

	for (AActor* Actor : FoundActors)
	{
		UE_LOG(LogTemp, Display, TEXT("Found Actor with Tag: %s"), *Actor->GetName());

		FLightData LightData;
		// PointLightComponent 검사
		UPointLightComponent* PointLightComp = Actor->FindComponentByClass<UPointLightComponent>();
		if (PointLightComp)
		{
			LightData.PointLight = PointLightComp;
			UE_LOG(LogTemp, Display, TEXT("Added PointLight: %s"), *PointLightComp->GetName());
		}

		// SpotLightComponent 검사
		USpotLightComponent* SpotLightComp = Actor->FindComponentByClass<USpotLightComponent>();
		if (SpotLightComp)
		{
			LightData.SpotLight = SpotLightComp;
			UE_LOG(LogTemp, Display, TEXT("Added SpotLight: %s"), *SpotLightComp->GetName());
		}

		// FLightData가 유효한 경우 추가
		if (LightData.PointLight || LightData.SpotLight)
		{
			GlobalLights.Add(LightData);
		}
	}

	if (GlobalLights.Num() == 0)
	{
		UE_LOG(LogTemp, Error, TEXT("No valid lights found in the level."));
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("No valid lights found in the level."));
		return false;
	}
	UE_LOG(LogTemp, Display, TEXT("GlobalLights initialized with %d lights for Room: %s"), GlobalLights.Num(), *RoomName);

	return true;
}

bool AOpenAIHttpClient::FindWall(FVector& OutWallNormal, bool& bHitUpper, bool& bHitLower, float MinTraceLength,
	float MaxTrace) const
{
	return true;
}

void AOpenAIHttpClient::OnResponseReceived(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bSucceeded)
{
    if(bSucceeded && Response.IsValid())
    {
        FString ResponseContent = Response->GetContentAsString();
        UE_LOG(LogTemp, Display, TEXT("ResponseContent = %s"), *ResponseContent);

        TSharedPtr<FJsonObject> JsonObject;
        TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ResponseContent);

        if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
        {
            FString Reply = JsonObject->GetStringField("reply");
            FString Task = JsonObject->GetStringField("task");

            // Details를 무조건 하드코딩된 값으로 설정
            FString Details = TEXT("LivingRoom"); // 원하는 방 이름으로 하드코딩
            UE_LOG(LogTemp, Display, TEXT("Hardcoded Details (RoomName): %s"), *Details);

            // 로그 출력
            UE_LOG(LogTemp, Display, TEXT("Original Task: %s"), *Task);
            UE_LOG(LogTemp, Display, TEXT("Reply: %s"), *Reply);

            // Pass the AI reply to UI
            OnReplyReceived(Reply);

        	// Normalize the task string
        	FString NormalizedTask = Task.ToLower().Replace(TEXT(" "), TEXT("_")).Replace(TEXT("lights"), TEXT("light")).Replace(TEXT("_the_"), TEXT("_"));
        	UE_LOG(LogTemp, Display, TEXT("Normalized Task: %s"), *NormalizedTask);

            if (NormalizedTask == "turn_on_light")
            {
                GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Executing Turn On Light"));
                //TurnOnLights(GlobalRoomName); // 하드코딩된 Details 사용
            	OnToggleLights();
            }
        	else if(NormalizedTask == "turn_off_light")
        	{
				GEngine->AddOnScreenDebugMessage(1, 5.f, FColor::Green, TEXT("Executing Turn Off Light"));
        		OnToggleLights();
        	}
            else if (NormalizedTask == "show_map")
            {
            	UE_LOG(LogTemp, Display, TEXT("Displaying map"));
            	// Example: Show map logic
            	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Map is now displayed."));
            	ShowMap(); // 필요시 다른 로직에도 하드코딩된 값 사용
            	PostProcess();
            }
            else
            {
                UE_LOG(LogTemp, Warning, TEXT("Unknown task: %s"), *NormalizedTask);
                GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("Unknown Task: %s"), *NormalizedTask));
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Failed to parse JSON response."));
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("HTTP Request Failed."));
    }
}






