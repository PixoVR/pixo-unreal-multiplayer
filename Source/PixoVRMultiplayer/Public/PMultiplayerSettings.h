// Copyright 2023 PixoVR Corp. All Rights Reserved.

#pragma once

#include "PMultiplayerSettings.generated.h"

UENUM(BlueprintType)
enum class EPMultiplayerRegions : uint8
{
	NA_PRODUCTION = 0 UMETA(DisplayName = "NA - Production"),
	NA_DEVELOPMENT UMETA(DisplayName = "NA - Development"),
	NA_STAGING UMETA(DisplayName = "NA - Staging"),
	SA_PRODUCTION UMETA(DisplayName = "SA - Production"),
	CUSTOM UMETA(DisplayName = "Custom"),
};

UCLASS(config = Game, defaultconfig)
class PIXOVRMULTIPLAYER_API UPMultiplayerSettings : public UObject
{
	GENERATED_UCLASS_BODY()

public:
	/** 
		Multiplayer Server Region, which defaults to NA Production.
	*/
	UPROPERTY(Config, EditAnywhere, Category = "Pixo Multiplayer")
	EPMultiplayerRegions ServerRegion;

	/**
		Multiplayer Server URI, which defaults to the URL for NA Production.
		Custom allows a user to define whatever they'd like.
	*/
	UPROPERTY(Config, EditAnywhere, Category = "Pixo Multiplayer", meta = (DisplayName = "Server URL"))
	FString ServerURI;

	/** Is Multiplayer Enabled, just a flag to let other developers know 
		that there should be no calls made to multiplayer is disabled.
	*/
	UPROPERTY(Config, EditAnywhere, Category = "Pixo Multiplayer", meta = (DisplayName = "Is Multiplayer Enabled"))
	bool bIsMultiplayerEnabled;

#if WITH_EDITORONLY_DATA
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:

	FString ResolveRegionURL(EPMultiplayerRegions MultiplayerServerRegion);
};
