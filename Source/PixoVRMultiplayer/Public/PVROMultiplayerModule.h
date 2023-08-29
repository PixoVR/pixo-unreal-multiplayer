// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleInterface.h"

class FPVROMultiplayerFactory;
class UPMultiplayerSettings;

class FPVROMultiplayerModule : public IModuleInterface
{
protected:

	FPVROMultiplayerFactory* Factory;

public:

	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
	void OnPostEngineInit();

	static inline FPVROMultiplayerModule& Get()
	{
		return FModuleManager::LoadModuleChecked<FPVROMultiplayerModule>("PixoVRMultiplayer");
	}

	static inline bool IsAvailable()
	{
		return FModuleManager::Get().IsModuleLoaded("PixoVRMultiplayer");
	}

	/** Getter for internal settings object to support runtime configuration changes */
	UPMultiplayerSettings* GetSettings() const;
};

typedef TSharedPtr<FPVROMultiplayerModule, ESPMode::ThreadSafe> FPVROMultiplayerModulePtr;