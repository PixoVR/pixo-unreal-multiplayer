// Copyright 2023 PixoVR Corp. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "PMultiplayerSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FFindSessionsComplete, bool, Success, bool, bAutoJoining);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FJoinSessionComplete, FName, SessionName, bool, Success);

/**
	\class UPMultiplayerSubsystem
	\brief A subsystem that contains functionality for matchmaking and multiplayer.

	UPMultiplayerSubsystem contains functionality to interact with multiplayer 
	matchmaking and join sessions.
 */
UCLASS(BlueprintType, Blueprintable)
class PIXOVRMULTIPLAYER_API UPMultiplayerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	UPMultiplayerSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "Multiplayer")
	void SetUserInfo(FString InUserName, int InUserOrgId);

	UFUNCTION(BlueprintCallable, Category = "Multiplayer")
	void SetModuleInfo(int InModuleId, FString InModuleVersion);

	UFUNCTION(BlueprintCallable, Category = "Multiplayer")
	bool FindSessions(float InTimeoutInSeconds = 120.f, int InOrgId = -1, int InModuleId = -1, FString InUserName = "", FString InModuleVersion = "");

	UFUNCTION(BlueprintCallable, Category = "Multiplayer")
	bool JoinFirstSession();

	UFUNCTION(BlueprintCallable, Category = "Multiplayer")
	void DestroySession();

	UFUNCTION(BlueprintPure, Category = "Multiplayer")
	int32 GetNetworkVersion();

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

private:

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

	int32 NetworkVersion;
};
