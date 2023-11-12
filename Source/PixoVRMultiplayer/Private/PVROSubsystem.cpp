// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#include "PVROSubsystem.h"
#include "HAL/RunnableThread.h"
#include "PVROnlineSession.h"
#include "PVROMultiplayerIdentity.h"
#include "VoiceInterfaceImpl.h"
#include "PVROMultiplayerModule.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"

DEFINE_LOG_CATEGORY_STATIC(LogPVROSubSystem, Log, All);

#define Verbose(pmt, ...) UE_LOG(LogPVROSubSystem, Verbose, TEXT(pmt), ##__VA_ARGS__)
#define Log(pmt, ...) UE_LOG(LogPVROSubSystem, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogPVROSubSystem, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPVROSubSystem, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPVROSubSystem, Fatal, TEXT(pmt), ##__VA_ARGS__)

IOnlineSessionPtr FPVROSubsystem::GetSessionInterface() const
{
	return SessionInterface;
}

IOnlineFriendsPtr FPVROSubsystem::GetFriendsInterface() const
{
	return nullptr;
}

IOnlinePartyPtr FPVROSubsystem::GetPartyInterface() const
{
	return nullptr;
}

IOnlineGroupsPtr FPVROSubsystem::GetGroupsInterface() const
{
	return nullptr;
}

IOnlineSharedCloudPtr FPVROSubsystem::GetSharedCloudInterface() const
{
	return nullptr;
}

IOnlineUserCloudPtr FPVROSubsystem::GetUserCloudInterface() const
{
	return nullptr;
}

IOnlineEntitlementsPtr FPVROSubsystem::GetEntitlementsInterface() const
{
	return nullptr;
};

IOnlineLeaderboardsPtr FPVROSubsystem::GetLeaderboardsInterface() const
{
	return nullptr;
}

IOnlineVoicePtr FPVROSubsystem::GetVoiceInterface() const
{
	return nullptr;
}

IOnlineExternalUIPtr FPVROSubsystem::GetExternalUIInterface() const
{
	return nullptr;
}

IOnlineTimePtr FPVROSubsystem::GetTimeInterface() const
{
	return nullptr;
}

IOnlineIdentityPtr FPVROSubsystem::GetIdentityInterface() const
{
	return IdentityInterface;
}

IOnlineTitleFilePtr FPVROSubsystem::GetTitleFileInterface() const
{
	return nullptr;
}

IOnlineEventsPtr FPVROSubsystem::GetEventsInterface() const
{
	return nullptr;
}

IOnlineAchievementsPtr FPVROSubsystem::GetAchievementsInterface() const
{
	return nullptr;
}

IOnlineSharingPtr FPVROSubsystem::GetSharingInterface() const
{
	return nullptr;
}

IOnlineUserPtr FPVROSubsystem::GetUserInterface() const
{
	return nullptr;
}

IOnlineMessagePtr FPVROSubsystem::GetMessageInterface() const
{
	return nullptr;
}

IOnlinePresencePtr FPVROSubsystem::GetPresenceInterface() const
{
	return nullptr;
}

IOnlineChatPtr FPVROSubsystem::GetChatInterface() const
{
	return nullptr;
}

IOnlineTurnBasedPtr FPVROSubsystem::GetTurnBasedInterface() const
{
	return nullptr;
}

IOnlineTournamentPtr FPVROSubsystem::GetTournamentInterface() const
{
	return nullptr;
}

IOnlineStatsPtr FPVROSubsystem::GetStatsInterface() const
{
	return nullptr;
}

bool FPVROSubsystem::Tick(float DeltaTime)
{
	if (!FOnlineSubsystemImpl::Tick(DeltaTime))
	{
		return false;
	}

 	if (SessionInterface.IsValid())
 	{
 		SessionInterface->Tick(DeltaTime);
 	}

	return true;
}

#ifdef UE_EDITOR
void static PrintToScreen(int32 Key, float Time, FColor MessageColor, FString Message)
{
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(Key, Time, MessageColor, Message);
}
#endif

bool FPVROSubsystem::Init()
{
	const bool bPixoVRInit = true;

	Log("Initializing the PVROSubsystem!");
	if (bPixoVRInit)
	{
		FString SubsystemFilePath = FPaths::Combine(FPaths::ProjectPersistentDownloadDir(), TEXT("pixo_onlinesubsystem.ini"));
		IPlatformFile& FileManager = FPlatformFileManager::Get().GetPlatformFile();
		
		if (!GConfig->GetString(TEXT("/Script/ApexSDK.ApexSDKSettings"), TEXT("ModuleVersion"), ModuleVersion, GEngineIni))
		{
			int MajorVersion = 0, MinorVersion = 0, PatchVersion = 0;
			GConfig->GetInt(TEXT("/Script/ApexSDK.ApexSDKSettings"), TEXT("MajorVerison"), MajorVersion, GEngineIni);
			GConfig->GetInt(TEXT("/Script/ApexSDK.ApexSDKSettings"), TEXT("MinorVersion"), MinorVersion, GEngineIni);
			GConfig->GetInt(TEXT("/Script/ApexSDK.ApexSDKSettings"), TEXT("PatchVersion"), PatchVersion, GEngineIni);
			ModuleVersion = FString::Printf(TEXT("%i.%.2i.%.2i"), MajorVersion, MinorVersion, PatchVersion);
		}

		GConfig->GetInt(TEXT("/Script/ApexSDK.ApexSDKSettings"), TEXT("ModuleId"), ModuleId, GEngineIni);

		FString ServerRegion;
		EPMultiplayerRegions ConfigRegionEnum;
		if (!GConfig->GetString(TEXT("/Script/PixoVRMultiplayerEditor.PMultiplayerSettings"), TEXT("ServerRegion"), ServerRegion, GGameIni))
		{
			Warn("Failed to get the Server Region, falling back to custom!");
			ConfigRegionEnum = EPMultiplayerRegions::CUSTOM;
		}
		else
		{
			ConfigRegionEnum = UPixoMultiplayerFunctionLibrary::GetMultiplayerRegionFromString(ServerRegion);
			if (ConfigRegionEnum == EPMultiplayerRegions::INVALID)
			{
				ConfigRegionEnum = EPMultiplayerRegions::CUSTOM;
			}
		}

		MultiplayerRegion = ConfigRegionEnum;

		MultiplayerURL = UPixoMultiplayerFunctionLibrary::ResolveRegionURL(MultiplayerRegion);

		Warn("Multiplayer url is %s.", *MultiplayerURL);

		FString ConnectionString = "wss://";
		if (!MultiplayerURL.IsEmpty())
		{
			ConnectionString = "wss://";
			if (MultiplayerURL.Contains(TEXT("ws://")))
			{
				ConnectionString = "ws://";
				Warn("This looks to be a normal web socket. Make sure you use this only for testing.");
			}

			MultiplayerURL.RemoveFromStart(ConnectionString);
			MultiplayerURL.RemoveFromStart(TEXT("https://"));
			MultiplayerURL.RemoveFromEnd(TEXT("/"));

			MultiplayerURL = ConnectionString + MultiplayerURL;
		}

 		SessionInterface = MakeShareable(new FPVROnlineSession(this));
		IdentityInterface = MakeShareable(new FPVROIdentity(this));

#if !UE_SERVER
		WebSocket.OnWebSocketConnected().AddLambda([&]() -> void { Log("Web socket connected!"); });
		WebSocket.OnWebSocketConnectFailed().AddLambda([&](const FString& Error) -> void { Warn("Web socket failed to connect because %s", *Error); });
		WebSocket.OnWebSocketDisconnected().AddLambda([&](int32 StatusCode, const FString& Reason, bool bWasClean) -> 
			void { Warn("Web socket disconnected %s w/ status code %d for reason %s", bWasClean ? "cleanly" : "not cleanly", StatusCode, *Reason); });
#endif
	}
	else
	{
		Shutdown();
	}

	return bPixoVRInit;
}

bool FPVROSubsystem::ConnectWebsocket(FString URL, FString AuthenticationKey)
{
#if UE_SERVER
	return false;
#else
	Warn("Multiplayer url is %s.", *URL);
	return WebSocket.AttemptConnect(URL, TEXT(""), AuthenticationKey);
#endif
}

bool FPVROSubsystem::Shutdown()
{
	FOnlineSubsystemImpl::Shutdown();

	WebSocket.Disconnect();

	if (SessionInterface.IsValid())
	{
		SessionInterface->CancelFindSessions();
	}
	
#define DESTRUCT_INTERFACE(Interface) \
	if (Interface.IsValid()) \
	{ \
		ensure(Interface.IsUnique()); \
		Interface = nullptr; \
	}

	// Destruct the interfaces
	DESTRUCT_INTERFACE(SessionInterface);

#undef DESTRUCT_INTERFACE

	return true;
}

FString FPVROSubsystem::GetAppId() const
{
	return TEXT("");
}

bool FPVROSubsystem::Exec(UWorld* InWorld, const TCHAR* Cmd, FOutputDevice& Ar)
{
	if (FOnlineSubsystemImpl::Exec(InWorld, Cmd, Ar))
	{
		return true;
	}
	return false;
}
FText FPVROSubsystem::GetOnlineServiceName() const
{
	return NSLOCTEXT("PixoVRMultiplayer", "OnlineServiceName", "PixoVR");
}

bool FPVROSubsystem::FindSessions(const TSharedRef<FOnlineSessionSearch>& SearchSettings)
{
	FString ServerVersion, UserKey;
	SearchSettings->QuerySettings.Get<int32>(FName(TEXT("OrgID")), UserOrgId);
	SearchSettings->QuerySettings.Get<int32>(FName(TEXT("ModuleID")), ModuleId);
	SearchSettings->QuerySettings.Get<FString>(FName(TEXT("ModuleVersion")), ModuleVersion);
	SearchSettings->QuerySettings.Get<FString>(FName(TEXT("UserName")), UserName);
	SearchSettings->QuerySettings.Get<FString>(FName(TEXT("UserKey")), UserKey);
	SearchSettings->QuerySettings.Get<FString>(FName(TEXT("ServerVersion")), ServerVersion);

	IdentityInterface->SetPlayerNickname(0, UserName);

	Log("Finding sessions for Module ID %d with Org ID %d.", ModuleId, UserOrgId);
	if (UserOrgId < 0 || ModuleId < 0)
	{
		Error("Invalid OrgId or ModuleId used when finding a session.");
		return false;
	}

#if UE_SERVER
	return false;
#else
	bool bCanFindSession = true;
	// Setup the websocket here instead! Make a fresh one every time.

	if (!WebSocket.IsWebsocketConnected())
	{
		bCanFindSession = ConnectWebsocket(MultiplayerURL, UserKey);
	}

	if (bCanFindSession)
	{
		WebSocket.RequestMatchMake(UserOrgId, ModuleId, ServerVersion);
	}

	return bCanFindSession;
#endif
}

#undef Fatal
#undef Error
#undef Warn
#undef Log
#undef Verbose