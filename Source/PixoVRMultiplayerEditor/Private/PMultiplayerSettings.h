// Copyright 2023 PixoVR Corp. All Rights Reserved.

#pragma once

#include "PMultiplayerFunctionLibrary.h"
#include "PMultiplayerSettings.generated.h"

UCLASS(config = Game, defaultconfig)
class UPMultiplayerSettings : public UObject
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
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR|Multiplayer", meta = (DisplayName = "Server URL"))
	FString ServerURI;

	/** Is Multiplayer Enabled, just a flag to let other developers know 
		that there should be no calls made to multiplayer is disabled.
	*/
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR|Multiplayer", meta = (DisplayName = "Is Multiplayer Enabled"))
	bool bIsMultiplayerEnabled;

	/** ServerMatchVersion, a general version number that the client and
		servers use to ensure they are compatible with each other. Will 
		require manual changes to ensure it doesn't break.
	*/
	UPROPERTY(Config, EditAnywhere, Category = "PixoVR|Multiplayer", meta = (DisplayName = "Server Match Version"))
	uint32 ServerMatchVersion;

#if WITH_EDITORONLY_DATA
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:

	FString ResolveRegionURL(EPMultiplayerRegions MultiplayerServerRegion);
};
