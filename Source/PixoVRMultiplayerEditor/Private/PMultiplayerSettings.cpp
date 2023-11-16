// Copyright 2023 PixoVR Corp. All Rights Reserved.

#include "PMultiplayerSettings.h"

#if WITH_EDITOR
#include "GeneralProjectSettings.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogPMultiplayerSettings, Log, All);

#define Log(pmt, ...)	UE_LOG(LogPMultiplayerSettings, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...)	UE_LOG(LogPMultiplayerSettings, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPMultiplayerSettings, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPMultiplayerSettings, Fatal, TEXT(pmt), ##__VA_ARGS__)

UPMultiplayerSettings::UPMultiplayerSettings(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ServerURI = TEXT("");
	bIsMultiplayerEnabled = true;
}

void UPMultiplayerSettings::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
#if WITH_EDITOR
	if (PropertyChangedEvent.Property != nullptr)
	{
	}
#endif
	if (PropertyChangedEvent.ChangeType != EPropertyChangeType::Interactive)
	{
		SaveConfig();
		GConfig->Flush(true);
	}

	Super::PostEditChangeProperty(PropertyChangedEvent);
}


#undef Fatal
#undef Error
#undef Warn
#undef Log