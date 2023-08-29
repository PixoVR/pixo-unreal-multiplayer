// Copyright 2023 PixoVR Corp. All Rights Reserved.

#include "PMultiplayerSettings.h"

#if WITH_EDITORONLY_DATA
#include "GeneralProjectSettings.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogPMultiplayerSettings, Log, All);

#define Log(pmt, ...)	UE_LOG(LogPMultiplayerSettings, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...)	UE_LOG(LogPMultiplayerSettings, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPMultiplayerSettings, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPMultiplayerSettings, Fatal, TEXT(pmt), ##__VA_ARGS__)

const FString MultiplayerRegionURLArray[] = {
	TEXT("wss://match.apex.pixovr.com/matchmake"),
	TEXT("wss://match.apex.dev.pixovr.com/matchmake"),
	TEXT("wss://match.apex.stage.pixovr.com/matchmake"),
	TEXT("ws://95.177.214.197:30600/matchmaking/matchmake")
};

UPMultiplayerSettings::UPMultiplayerSettings(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ServerRegion = EPMultiplayerRegions::NA_PRODUCTION;
	ServerURI = ResolveRegionURL(ServerRegion);
	bIsMultiplayerEnabled = true;
}

FString UPMultiplayerSettings::ResolveRegionURL(EPMultiplayerRegions MultiplayerServerRegion)
{
	if (MultiplayerServerRegion == EPMultiplayerRegions::CUSTOM)
	{
		return ServerURI;
	}

	int ArrayLength = sizeof(MultiplayerRegionURLArray) / sizeof(FString);
	if ((int)ServerRegion >= ArrayLength)
	{
		return TEXT("");
	}

	return MultiplayerRegionURLArray[(int)ServerRegion];
}

#if WITH_EDITORONLY_DATA
void UPMultiplayerSettings::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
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
	Super::PostEditChangeProperty(PropertyChangedEvent);
}

#endif

#undef Fatal
#undef Error
#undef Warn
#undef Log