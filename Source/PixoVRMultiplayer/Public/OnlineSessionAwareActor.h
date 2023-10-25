// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MultiplayerSessionDataTypes.h"
#include "GameFramework/Actor.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "PVROnlineSession.h"
#include "OnlineSessionAwareActor.generated.h"

UCLASS(BlueprintType, Blueprintable)
class PIXOVRMULTIPLAYER_API AOnlineSessionAwareActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AOnlineSessionAwareActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	

	UFUNCTION(BlueprintImplementableEvent, BlueprintCosmetic, Category = "Multiplayer Content|Online Session Aware|Actor")
	void OnFindSessionsStart();
	
	UFUNCTION(BlueprintImplementableEvent, BlueprintCosmetic, Category = "Multiplayer Content|Online Session Aware|Actor")
	void OnFindSessionsComplete(bool bWasSuccessful);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCosmetic, Category = "Multiplayer Content|Online Session Aware|Actor")
	void OnCancelFindSessionsComplete(bool bWasSuccessful);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCosmetic, Category = "Multiplayer Content|Online Session Aware|Actor")
	void OnJoinSessionStart();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCosmetic, Category = "Multiplayer Content|Online Session Aware|Actor")
	void OnJoinSessionComplete(FName SessionName, EJoinSessionCompleteResult Result);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCosmetic, Category = "Multiplayer Content|Online Session Aware|Actor")
	void OnStartSessionComplete(FName SessionName, bool bWasSuccessful);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCosmetic, Category = "Multiplayer Content|Online Session Aware|Actor")
	void OnEndSessionComplete(FName SessionName, bool bWasSuccessful);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCosmetic, Category = "Multiplayer Content|Online Session Aware|Actor")
	void OnDestroySessionComplete(FName SessionName, bool bWasSuccessful);

protected:
	
	void HandleOnFindSessionsStart();
	void HandleOnFindSessionsComplete(bool bWasSuccessful);
	void HandleOnCancelFindSessionsComplete(bool bWasSuccessful);
	void HandleOnJoinSessionStart();
	void HandleOnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
	void HandleOnStartSessionComplete(FName SessionName, bool bWasSuccessful);
	void HandleOnEndSessionComplete(FName SessionName, bool bWasSuccessful);
	void HandleOnDestroySessionComplete(FName SessionName, bool bWasSuccessful);

protected:

	FOnFindSessionsStartDelegate OnFindSessionsStartDelegate;
	FOnFindSessionsCompleteDelegate OnFindSessionsCompleteDelegate;
	FOnCancelFindSessionsCompleteDelegate OnCancelFindSessionsCompleteDelegate;
	FOnJoinSessionStartDelegate OnJoinSessionStartDelegate;
	FOnJoinSessionCompleteDelegate OnJoinSessionCompleteDelegate;
	FOnStartSessionCompleteDelegate OnStartSessionCompleteDelegate;
	FOnEndSessionCompleteDelegate OnEndSessionCompleteDelegate;
	FOnDestroySessionCompleteDelegate OnDestroySessionCompleteDelegate;
};
