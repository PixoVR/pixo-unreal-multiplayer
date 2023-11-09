// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "PVROAsyncTaskManager.h"
#include "PVROPackage.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnAsyncFindServersComplete, bool);
typedef FOnAsyncFindServersComplete::FDelegate FOnAsyncFindServersCompleteDelegate;

class FPVROFindServerTaskBase : public FPVROAsyncTask
{
private:

	bool bInit;

	bool bServerRefreshComplete;

	FPVROFindServerTaskBase()
		: bInit(false)
		, bServerRefreshComplete(false)
		, ElapsedTime(0.0f)
		, SearchSettings(NULL)
	{
	}

PACKAGE_SCOPE:

	float ElapsedTime;

	TSharedPtr<class FOnlineSessionSearch> SearchSettings;

public:

	FPVROFindServerTaskBase(class FPVROSubsystem* InSubsystem, const TSharedPtr<class FOnlineSessionSearch>& InSearchSettings)
		: FPVROAsyncTask(InSubsystem)
		, bInit(false)
		, bServerRefreshComplete(false)
		, ElapsedTime(0.0f)
		, SearchSettings(InSearchSettings)
	{	
	}

	virtual void Tick() override;
	virtual void Finalize() override;
};