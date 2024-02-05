// Fill out your copyright notice in the Description page of Project Settings.


#include "PixoMultiplayerFunctionLibrary.h"
#include "PixoMultiplayerSubsystem.h"

static const FString MultiplayerRegionURLArray[] = {
	TEXT("wss://apex.pixovr.com/matchmaking/matchmake"),
	TEXT("wss://apex.dev.pixovr.com/matchmaking/matchmake"),
	TEXT("wss://apex.stage.pixovr.com/matchmaking/matchmake"),
	TEXT("ws://saudi.apex.pixovr.com/matchmaking/matchmake")
};

static TMap<FString, EPMultiplayerRegions> MultiplayerServerRegions;

UPixoMultiplayerFunctionLibrary::UPixoMultiplayerFunctionLibrary()
{
	MultiplayerServerRegions.Add("NA_PRODUCTION", EPMultiplayerRegions::NA_PRODUCTION);
	MultiplayerServerRegions.Add("NA_DEVELOPMENT", EPMultiplayerRegions::NA_DEVELOPMENT);
	MultiplayerServerRegions.Add("NA_STAGING", EPMultiplayerRegions::NA_STAGING);
	MultiplayerServerRegions.Add("SA_PRODUCTION", EPMultiplayerRegions::SA_PRODUCTION);
	MultiplayerServerRegions.Add("CUSTOM", EPMultiplayerRegions::CUSTOM);
}

FString UPixoMultiplayerFunctionLibrary::ResolveRegionURL(EPMultiplayerRegions MultiplayerServerRegion)
{
	if (MultiplayerServerRegion == EPMultiplayerRegions::CUSTOM)
	{
		FString CustomURL = "";
		GConfig->GetString(TEXT("/Script/PixoVRMultiplayerEditor.PMultiplayerSettings"), TEXT("ServerURI"), CustomURL, GGameIni);
		return CustomURL;
	}

	int ArrayLength = sizeof(MultiplayerRegionURLArray) / sizeof(FString);
	if ((int)MultiplayerServerRegion >= ArrayLength)
	{
		return TEXT("");
	}

	return MultiplayerRegionURLArray[(int)MultiplayerServerRegion];
}

EPMultiplayerRegions UPixoMultiplayerFunctionLibrary::GetMultiplayerRegionFromString(FString EnumString)
{
	if (MultiplayerServerRegions.Contains(EnumString))
	{
		return MultiplayerServerRegions[EnumString];
	}

	return EPMultiplayerRegions::INVALID;
}

FString UPixoMultiplayerFunctionLibrary::GetStringFromMultiplayerRegion(EPMultiplayerRegions Enum)
{
	for (TPair<FString, EPMultiplayerRegions> MapPair : MultiplayerServerRegions)
	{
		if (MapPair.Value == Enum)
		{
			return MapPair.Key;
		}
	}

	return TEXT("INVALID");
}

bool UPixoMultiplayerFunctionLibrary::FindSessions(UObject* WorldContextObject, float InTimeoutInSeconds, bool bAutoJoinSession)
{
	UPixoMultiplayerSubsystem* MultiplayerSubsystem = GEngine->GetEngineSubsystem<UPixoMultiplayerSubsystem>();
	MultiplayerSubsystem->bAutoJoinSession = bAutoJoinSession;
	return MultiplayerSubsystem->FindSessions(WorldContextObject, InTimeoutInSeconds);
}

bool UPixoMultiplayerFunctionLibrary::JoinFirstSession()
{
	return GEngine->GetEngineSubsystem<UPixoMultiplayerSubsystem>()->JoinFirstSession();
}

void UPixoMultiplayerFunctionLibrary::DestroySession()
{
	GEngine->GetEngineSubsystem<UPixoMultiplayerSubsystem>()->DestroySession();
}

FString UPixoMultiplayerFunctionLibrary::GetNetworkVersion()
{
	return GEngine->GetEngineSubsystem<UPixoMultiplayerSubsystem>()->GetNetworkVersion();
}