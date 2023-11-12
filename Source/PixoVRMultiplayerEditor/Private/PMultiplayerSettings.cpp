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
	ServerRegion = EPMultiplayerRegions::NA_PRODUCTION;
	ServerURI = ResolveRegionURL(ServerRegion);
	bIsMultiplayerEnabled = true;
}

FString UPMultiplayerSettings::ResolveRegionURL(EPMultiplayerRegions MultiplayerServerRegion)
{
	return UPixoMultiplayerFunctionLibrary::ResolveRegionURL(MultiplayerServerRegion);
}

void UPMultiplayerSettings::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
#if WITH_EDITOR
	if (PropertyChangedEvent.Property != nullptr)
	{
		const FName PropertyName(PropertyChangedEvent.Property->GetFName());
		if (PropertyName == GET_MEMBER_NAME_CHECKED(UPMultiplayerSettings, ServerRegion))
		{
			ServerURI = ResolveRegionURL(ServerRegion);

			if (UPMultiplayerSettings* Settings = GetMutableDefault<UPMultiplayerSettings>())
			{
				Settings->ServerURI = ServerURI;
				Settings->UpdateSinglePropertyInConfigFile(
					Settings->GetClass()->FindPropertyByName(
						GET_MEMBER_NAME_CHECKED(UPMultiplayerSettings, ServerURI)), Settings->GetDefaultConfigFilename());
			}
		}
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