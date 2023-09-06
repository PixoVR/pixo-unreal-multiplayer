// Fill out your copyright notice in the Description page of Project Settings.


#include "PMultiplayerFunctionLibrary.h"

static const FString MultiplayerRegionURLArray[] = {
	TEXT("wss://match.apex.pixovr.com/matchmake"),
	TEXT("wss://match.apex.dev.pixovr.com/matchmake"),
	TEXT("wss://match.apex.stage.pixovr.com/matchmake"),
	TEXT("ws://95.177.214.197:30600/matchmaking/matchmake")
};

FString UPMultiplayerFunctionLibrary::ResolveRegionURL(EPMultiplayerRegions MultiplayerServerRegion)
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