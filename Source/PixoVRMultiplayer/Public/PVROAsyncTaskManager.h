// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "OnlineAsyncTaskManager.h"
#include "PVROPackage.h"

// Indicates that the JSON file has wrong format.
const FString ReplyInvalidJSON = TEXT("InvalidJSON");

// Everything went OK.
const FString ReplyOK = TEXT("OK");

// Input/Output error. Issues reading stream.
const FString ReplyIOError = TEXT("IOError");

// Process is pending.
const FString ReplyPending = TEXT("Pending");

// Invalid ModuleID.
const FString ReplyInvalidModuleID = TEXT("InvalidModuleID");


class FPVROAsyncTask : public FOnlineAsyncTaskBasic<class FPVROSubsystem>
{
PACKAGE_SCOPE:
	FPVROAsyncTask()
		: FOnlineAsyncTaskBasic(NULL)
	{
	}

public:

	FPVROAsyncTask(class FPVROSubsystem* InSubsystem)
		: FOnlineAsyncTaskBasic(InSubsystem)
	{
	}

	virtual ~FPVROAsyncTask()
	{
	}
};

class FPVROAsyncTaskManager : public FOnlineAsyncTaskManager
{
protected:

	class FPVROSubsystem* OnlineSubsystem;

public:

	FPVROAsyncTaskManager(class FPVROSubsystem* InOnlineSubsystem)
		: OnlineSubsystem(InOnlineSubsystem)
	{
	}

	virtual ~FPVROAsyncTaskManager()
	{
	}

	virtual void OnlineTick() override;

	static FString ServerURL;
	static FString ServerVersion;
};
