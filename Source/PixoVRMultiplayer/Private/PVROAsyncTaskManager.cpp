// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#include "PVROAsyncTaskManager.h"

FString FPVROAsyncTaskManager::ServerURL = TEXT("127.0.0.1:8000");
FString FPVROAsyncTaskManager::ServerVersion = TEXT("1.00.00");

void FPVROAsyncTaskManager::OnlineTick()
{
	check(OnlineSubsystem);
	check(FPlatformTLS::GetCurrentThreadId() == OnlineThreadId || !FPlatformProcess::SupportsMultithreading());
}

