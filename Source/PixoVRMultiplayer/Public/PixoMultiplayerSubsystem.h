// Copyright 2023 PixoVR Corp. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "PixoMultiplayerTypes.h"

#if PLATFORM_ANDROID
#include "Android/AndroidJNI.h"
#include "Android/AndroidApplication.h"

#include <android_native_app_glue.h>
#endif

#include "PixoMultiplayerSubsystem.generated.h"

/**
	\class UPixoMultiplayerSubsystem
	\brief A subsystem that contains functionality for matchmaking and multiplayer.

	UPixoMultiplayerSubsystem contains functionality to interact with multiplayer 
	matchmaking and join sessions.
 */
UCLASS(BlueprintType, Blueprintable)
class PIXOVRMULTIPLAYER_API UPixoMultiplayerSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

public:

	UPixoMultiplayerSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Multiplayer", meta = (WorldContext = "WorldContextObject"))
	bool FindSessions(UObject* WorldContextObject = nullptr, float InTimeoutInSeconds = 120.f);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Multiplayer")
	bool JoinFirstSession();

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Multiplayer")
	void DestroySession();

	UFUNCTION(BlueprintPure, Category = "PixoVR|Multiplayer")
	FString GetNetworkVersion();

public:
	
	UPROPERTY(BlueprintAssignable)
	FFindSessionsComplete FindSessionsComplete;

	UPROPERTY(BlueprintAssignable)
	FJoinSessionComplete JoinSessionComplete;

	UPROPERTY(BlueprintReadOnly)
	bool bMultiplayerEnabled;

	UPROPERTY(BlueprintReadWrite)
	bool bAutoJoinSession;

private:

	UGameInstance* GetGameInstance();
	bool JoinSession(const FOnlineSessionSearchResult& SearchResult);
	
	void OnFindSessionsComplete(bool bWasSuccessful);
	void OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
	void OnEndSessionComplete(FName SessionName, bool bWasSuccessful);
	void OnDestroySessionComplete(FName SessionName, bool bWasSuccessful);

	uint32 GetNetworkOverrideVersion();

	void LogToAndroid(int Severity, const FString& Text);

private:

#if PLATFORM_ANDROID
	jmethodID LogToAndroidFunction;
#endif

	TSharedPtr<FOnlineSessionSearch> CurrentSearch;

	FOnFindSessionsCompleteDelegate OnFindSessionsCompleteDelegate;
	FOnJoinSessionCompleteDelegate OnJoinSessionCompleteDelegate;
	FOnEndSessionCompleteDelegate OnEndSessionCompleteDelegate;
	FOnDestroySessionCompleteDelegate OnDestroySessionCompleteDelegate;

	FDelegateHandle OnFindSessionsCompleteDelegateHandle;
	FDelegateHandle OnJoinSessionCompleteDelegateHandle;
	FDelegateHandle OnStartSessionCompleteDelegateHandle;
	FDelegateHandle OnEndSessionCompleteDelegateHandle;
	FDelegateHandle OnDestroySessionCompleteDelegateHandle;

	FString NetworkVersion;
	uint32 NetworkVersionValue;

#if WITH_EDITOR
	bool bFirstFindCalled;
#endif
};
