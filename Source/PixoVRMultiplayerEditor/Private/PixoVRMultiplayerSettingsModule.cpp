// Copyright HTC Corporation. All Rights Reserved.

#include "ISettingsModule.h"
#include "ISettingsSection.h"
#include "PMultiplayerSettings.h"

#define LOCTEXT_NAMESPACE "PixoVRMultiplayerSettings"

class FPixoVRMultiplayerSettingsModule : public IModuleInterface
{
	virtual void StartupModule() override
	{
		RegisterSettings();
	}

	virtual void ShutdownModule() override
	{
		if (UObjectInitialized())
		{
			UnregisterSettings();
		}
	}

private:
	// Callback for when the settings were saved.
	bool HandleSettingsSaved()
	{
		UPMultiplayerSettings* Settings = GetMutableDefault<UPMultiplayerSettings>();
		bool bIsValidate = false;
		// Do validate here
		bIsValidate = true;

		if (bIsValidate)
			Settings->SaveConfig();

		return true;
	}

	void RegisterSettings()
	{
		if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
		{
			// Register the settings
			ISettingsSectionPtr SettingsSection = SettingsModule->RegisterSettings("Project", "PixoVR", "Multiplayer",
				LOCTEXT("RuntimeSettingsName", "Multiplayer"),
				LOCTEXT("RuntimeSettingsDescription", "Configure Pixo Multiplayer settings"),
				GetMutableDefault<UPMultiplayerSettings>()
			);

			// Register the save handler to your settings, you might want to use it to
			// validate those or just act to settings changes.
			if (SettingsSection.IsValid())
			{
				SettingsSection->OnModified().BindRaw(this, &FPixoVRMultiplayerSettingsModule::HandleSettingsSaved);
			}
		}
	}

	void UnregisterSettings()
	{
		// Ensure to unregister all of your registered settings here, hot-reload would
		// otherwise yield unexpected results.

		if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
		{
			SettingsModule->UnregisterSettings("Project", "PixoVR", "Multiplayer");
		}
	}
};

IMPLEMENT_MODULE(FPixoVRMultiplayerSettingsModule, PixoVRMultiplayerEditor);

#undef LOCTEXT_NAMESPACE
