// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MultiplayerSessionDataTypes.generated.h"

UENUM(BlueprintType)
enum EJoinSessionCompleteResult
{
	/** The join worked as expected */
	Success,
	/** There are no open slots to join */
	SessionIsFull,
	/** The session couldn't be found on the service */
	SessionDoesNotExist,
	/** There was an error getting the session server's address */
	CouldNotRetrieveAddress,
	/** The user attempting to join is already a member of the session */
	AlreadyInSession,
	/** An error not covered above occurred */
	UnknownError
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBlueprintOnFindSessionsStart);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBlueprintOnJoinSessionStart);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBlueprintOnJoinSessionComplete, FName, SessionName, EJoinSessionCompleteResult, JoinSessionResult);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBlueprintOnCreateSessionComplete, FName, SessionName, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBlueprintOnStartSessionComplete, FName, SessionName, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBlueprintOnUpdateSessionComplete, FName, SessionName, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBlueprintOnEndSessionComplete, FName, SessionName, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBlueprintOnDestroySessionComplete, FName, SessionName, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBlueprintOnMatchmakingComplete, FName, SessionName, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBlueprintOnCancelMatchmakingComplete, FName, SessionName, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBlueprintOnFindSessionsComplete, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBlueprintOnCancelFindSessionsComplete, bool, bWasSuccessful);