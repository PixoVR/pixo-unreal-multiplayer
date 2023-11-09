// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MultiplayerSessionDataTypes.h"
#include "Components/ActorComponent.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "PVROnlineSession.h"
#include "OnlineSessionAwareComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PIXOVRMULTIPLAYER_API UOnlineSessionAwareComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UOnlineSessionAwareComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void BeginDestroy() override;

public:

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Multplayer|Online Session Aware")
	FBlueprintOnFindSessionsStart OnFindSessionsStart;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Multplayer|Online Session Aware")
	FBlueprintOnFindSessionsComplete OnFindSessionsComplete;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Multplayer|Online Session Aware")
	FBlueprintOnCancelFindSessionsComplete OnCancelFindSessionsComplete;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Multplayer|Online Session Aware")
	FBlueprintOnJoinSessionStart OnJoinSessionStart;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Multplayer|Online Session Aware")
	FBlueprintOnJoinSessionComplete OnJoinSessionComplete;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Multplayer|Online Session Aware")
	FBlueprintOnStartSessionComplete OnStartSessionComplete;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Multplayer|Online Session Aware")
	FBlueprintOnEndSessionComplete OnEndSessionComplete;

	UPROPERTY(BlueprintAssignable, Category = "PixoVR|Multplayer|Online Session Aware")
	FBlueprintOnDestroySessionComplete OnDestroySessionComplete;

private:

	void HandleOnFindSessionsStart();
	void HandleOnFindSessionsComplete(bool bWasSuccessful);
	void HandleOnCancelFindSessionsComplete(bool bWasSuccessful);
	void HandleOnJoinSessionStart();
	void HandleOnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
	void HandleOnStartSessionComplete(FName SessionName, bool bWasSuccessful);
	void HandleOnEndSessionComplete(FName SessionName, bool bWasSuccessful);
	void HandleOnDestroySessionComplete(FName SessionName, bool bWasSuccessful);

private:

	FOnFindSessionsStartDelegate OnFindSessionsStartDelegate;
	FOnFindSessionsCompleteDelegate OnFindSessionsCompleteDelegate;
	FOnCancelFindSessionsCompleteDelegate OnCancelFindSessionsCompleteDelegate;
	FOnJoinSessionStartDelegate OnJoinSessionStartDelegate;
	FOnJoinSessionCompleteDelegate OnJoinSessionCompleteDelegate;
	FOnStartSessionCompleteDelegate OnStartSessionCompleteDelegate;
	FOnEndSessionCompleteDelegate OnEndSessionCompleteDelegate;
	FOnDestroySessionCompleteDelegate OnDestroySessionCompleteDelegate;
};
