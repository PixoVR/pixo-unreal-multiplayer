// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PMultiplayerFunctionLibrary.generated.h"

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
UCLASS()
class PIXOVRMULTIPLAYER_API UPMultiplayerFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:

	UPMultiplayerFunctionLibrary();

	static FString ResolveRegionURL(EPMultiplayerRegions MultiplayerServerRegion);

	static EPMultiplayerRegions GetMultiplayerRegionFromString(FString EnumString);

	static FString GetStringFromMultiplayerRegion(EPMultiplayerRegions Enum);
};
