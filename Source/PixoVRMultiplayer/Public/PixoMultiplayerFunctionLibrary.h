// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PixoMultiplayerTypes.h"
#include "PixoMultiplayerFunctionLibrary.generated.h"

UENUM(BlueprintType)
enum class EPMultiplayerRegions : uint8
{
	NA_PRODUCTION = 0 UMETA(DisplayName = "NA - Production"),
	NA_DEVELOPMENT UMETA(DisplayName = "NA - Development"),
	NA_STAGING UMETA(DisplayName = "NA - Staging"),
	SA_PRODUCTION UMETA(DisplayName = "SA - Production"),
	CUSTOM UMETA(DisplayName = "Custom"),
	INVALID UMETA(DisplayName = "Invalid"),
};

/**
 * 
 */
UCLASS(Blueprintable)
class PIXOVRMULTIPLAYER_API UPixoMultiplayerFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:

	UPixoMultiplayerFunctionLibrary();

	static FString ResolveRegionURL(EPMultiplayerRegions MultiplayerServerRegion);

	static EPMultiplayerRegions GetMultiplayerRegionFromString(FString EnumString);

	static FString GetStringFromMultiplayerRegion(EPMultiplayerRegions Enum);

public:

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Multiplayer", meta=(WorldContext = "WorldContextObject"))
	static bool FindSessions(UObject* WorldContextObject, float InTimeoutInSeconds = 120.f, bool bAutoJoinSession = false);

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Multiplayer")
	static bool JoinFirstSession();

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Multiplayer")
	static void DestroySession();

	UFUNCTION(BlueprintCallable, Category = "PixoVR|Multiplayer")
	static FString GetNetworkVersion();
};
