// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "OnlineSubsystem.h"
#include "Modules/ModuleManager.h"

#define INVALID_INDEX -1

/** URL Prefix when using PixoVR socket connection */
#define NULL_URL_PREFIX TEXT("PixoVR.")

/** pre-pended to all NULL logging */
#undef ONLINE_LOG_PREFIX
#define ONLINE_LOG_PREFIX TEXT("PixoVR: ")