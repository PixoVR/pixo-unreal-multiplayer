// Copyright 2023 PixoVR Corp. All Rights Reserved.

#include "PixoMultiplayerSubsystem.h"
#include "GenericPlatform/GenericPlatformMisc.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "PVROnlineSession.h"
#include "PVROSubsystem.h"
#include "Misc/SecureHash.h"
#include "PixoConfig.h"
#include "PixoConfigSettings.h"
#include "PixoAuth.h"

#if ENGINE_MAJOR_VERSION == 4
#include "Misc/NetworkVersion.h"
#endif

#if WITH_EDITOR
#include "Editor/EditorEngine.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogPixoMultiplayerSubsystem, Log, All);

#define Log(pmt, ...)	UE_LOG(LogPixoMultiplayerSubsystem, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...)	UE_LOG(LogPixoMultiplayerSubsystem, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPixoMultiplayerSubsystem, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPixoMultiplayerSubsystem, Fatal, TEXT(pmt), ##__VA_ARGS__)

UPixoMultiplayerSubsystem::UPixoMultiplayerSubsystem()
	: UEngineSubsystem(),
	bAutoJoinSession(true)
{
	OnFindSessionsCompleteDelegate = FOnFindSessionsCompleteDelegate::CreateUObject(this, &UPixoMultiplayerSubsystem::OnFindSessionsComplete);
	OnJoinSessionCompleteDelegate = FOnJoinSessionCompleteDelegate::CreateUObject(this, &UPixoMultiplayerSubsystem::OnJoinSessionComplete);
	OnEndSessionCompleteDelegate = FOnEndSessionCompleteDelegate::CreateUObject(this, &UPixoMultiplayerSubsystem::OnEndSessionComplete);
	OnDestroySessionCompleteDelegate = FOnDestroySessionCompleteDelegate::CreateUObject(this, &UPixoMultiplayerSubsystem::OnDestroySessionComplete);
}

FString UPixoMultiplayerSubsystem::GetNetworkVersion()
{
	return NetworkVersion;
}

uint32 UPixoMultiplayerSubsystem::GetNetworkOverrideVersion()
{
	Log("Network override version is %d.", NetworkVersionValue);
	return NetworkVersionValue;
}

void UPixoMultiplayerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	UPixoConfigSettings* PixoConfigSettings = FPixoConfigModule::Get().GetSettings();

	if (PixoConfigSettings == nullptr)
	{
		FPixoConfigModule::Get().OnSettingsLoaded.AddLambda([&](UPixoConfigSettings* LoadedSettings) -> void {
#if WITH_EDITORONLY_DATA
			LoadedSettings->OnStaticEditorSettingsChanged.AddLambda([&](UPixoConfigSettings* UpdatedSettings) -> void {
				SetupNetworkSettings(UpdatedSettings);
			});
#endif
			LoadedSettings->OnStaticSettingsChanged.AddLambda([&](UPixoConfigSettings* UpdatedSettings) -> void {
				SetupNetworkSettings(UpdatedSettings);
			});
			SetupNetworkSettings(LoadedSettings);
		});
	}
	else
	{
#if WITH_EDITORONLY_DATA
		PixoConfigSettings->OnStaticEditorSettingsChanged.AddLambda([&](UPixoConfigSettings* UpdatedSettings) -> void {
			SetupNetworkSettings(UpdatedSettings);
		});
#endif
		PixoConfigSettings->OnStaticSettingsChanged.AddLambda([&](UPixoConfigSettings* UpdatedSettings) -> void {
			SetupNetworkSettings(UpdatedSettings);
		});
		SetupNetworkSettings(PixoConfigSettings);
	}

	FNetworkVersion::InvalidateNetworkChecksum();
	FNetworkVersion::GetLocalNetworkVersionOverride.BindUObject(this, &UPixoMultiplayerSubsystem::GetNetworkOverrideVersion);
}

void UPixoMultiplayerSubsystem::SetupNetworkSettings(UPixoConfigSettings* PixoConfigSettings)
{
	// TODO (MGruber) : Check if multiplayer information is available AND if the developer wants it enabled.
	bMultiplayerEnabled = PixoConfigSettings->bIsMultiplayerEnabled;
	NetworkVersion = PixoConfigSettings->ServerMatchVersion;

	Log("Loaded Network Version is %s.", *NetworkVersion);

	if (!NetworkVersion.IsEmpty())
	{
		FString NetworkHash = FMD5::HashAnsiString(*NetworkVersion);
		NetworkVersionValue = FParse::HexNumber(*NetworkHash);
	}
	else
	{
		Error("Your network version is empty.");
	}
}

void UPixoMultiplayerSubsystem::Deinitialize()
{
	DestroySession();
}

bool UPixoMultiplayerSubsystem::FindSessions(UObject* WorldContextObject, float InTimeoutInSeconds)
{
	if (CurrentSearch.IsValid())
	{
		if (CurrentSearch->SearchState == EOnlineAsyncTaskState::InProgress)
		{
			Log("Already searching for a session.");
			return false;
		}
	}

	UPixoConfigSettings* PixoConfigSettings = FPixoConfigModule::Get().GetSettings();
	UPixoAuth* AuthSystem = GEngine->GetEngineSubsystem<UPixoAuth>();

	if (!AuthSystem->IsLoggedIn())
	{
		Log("No user logged in.");
		return false;
	}

	FPLoginData CurrentUser = AuthSystem->CurrentActiveLogin;
	FString SessionToken = CurrentUser.Token;

	int OrgId = CurrentUser.User.OrgId;
	int ModuleId = PixoConfigSettings->ModuleId;
	FString UserName = CurrentUser.User.FirstName + TEXT(" ") + CurrentUser.User.LastName;
	FString ModuleVersion = PixoConfigSettings->ModuleVersion;

	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (World != nullptr)
	{
		UGameInstance* GameInstance = World->GetGameInstance();
		if (GameInstance)
		{
			if (!IOnlineSubsystem::IsLoaded())
			{
				Warn("Online Subsystem not loaded.");
			}

			// We can remove this to make it optional.
			DestroySession();

			Log("Found game instance.");
			if (IOnlineSubsystem* const OnlineSubsystem = IOnlineSubsystem::Get())
			{
				Log("Got the online subsystem.");
				IOnlineSessionPtr Session = OnlineSubsystem->GetSessionInterface();
				if (Session.IsValid())
				{
					Log("We have a valid session.");
					CurrentSearch = MakeShareable(new FOnlineSessionSearch());
					CurrentSearch->QuerySettings.Set(FName(TEXT("OrgID")), OrgId, EOnlineComparisonOp::Equals);
					CurrentSearch->QuerySettings.Set(FName(TEXT("ModuleID")), ModuleId, EOnlineComparisonOp::Equals);
					CurrentSearch->QuerySettings.Set(FName(TEXT("UserName")), UserName, EOnlineComparisonOp::Equals);
					CurrentSearch->QuerySettings.Set(FName(TEXT("ModuleVersion")), ModuleVersion, EOnlineComparisonOp::Equals);
					CurrentSearch->QuerySettings.Set(FName(TEXT("UserKey")), SessionToken, EOnlineComparisonOp::Equals);
					CurrentSearch->QuerySettings.Set(FName(TEXT("ServerVersion")), NetworkVersion, EOnlineComparisonOp::Equals);
					CurrentSearch->TimeoutInSeconds = InTimeoutInSeconds;

					TSharedRef<FOnlineSessionSearch> CurrentSearchReference = CurrentSearch.ToSharedRef();

					OnFindSessionsCompleteDelegateHandle = Session->AddOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteDelegate);

				
					ULocalPlayer* const Player = GameInstance->GetFirstGamePlayer();
					return Session->FindSessions(*Player->GetPreferredUniqueNetId().GetUniqueNetId(), CurrentSearchReference);
				}
			}
		}
	}
	else
		Error("UPixoMultiplayerSubsystem::FindSessions: Couldn't get World")

	Warn("No suitable Online Subsystem is available.");
	return false;
}

void UPixoMultiplayerSubsystem::OnFindSessionsComplete(bool bWasSuccessful)
{
	IOnlineSubsystem* const OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineSessionPtr Session = OnlineSubsystem->GetSessionInterface();
		if (Session.IsValid())
		{
			Session->ClearOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteDelegateHandle);

			FindSessionsComplete.Broadcast(bWasSuccessful, bAutoJoinSession);
		}
	}

	if (bWasSuccessful && bAutoJoinSession)
	{
		JoinFirstSession();
	}
}

bool UPixoMultiplayerSubsystem::JoinFirstSession()
{
	if (CurrentSearch->SearchResults.Num() > 0)
	{
		return JoinSession(CurrentSearch->SearchResults[0]);
	}

	return false;
}

bool UPixoMultiplayerSubsystem::JoinSession(const FOnlineSessionSearchResult& SearchResult)
{
	bool bResult = false;
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		IOnlineSessionPtr Session = OnlineSubsystem->GetSessionInterface();
		if (Session.IsValid())
		{
			ULocalPlayer* const Player = GetGameInstance()->GetLocalPlayerByIndex(0);
			OnJoinSessionCompleteDelegateHandle = Session->AddOnJoinSessionCompleteDelegate_Handle(OnJoinSessionCompleteDelegate);
			bResult = Session->JoinSession(*Player->GetPreferredUniqueNetId(), NAME_GameSession, SearchResult);

			// Clear out the search upon starting to join
			CurrentSearch = nullptr;
		}
	}

	return bResult;
}

void UPixoMultiplayerSubsystem::OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	bool bJoinSuccessful = false;
	FString URL;
	if (Result == EOnJoinSessionCompleteResult::Success)
	{
		IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
		if (OnlineSubsystem)
		{
			bJoinSuccessful = true;

			IOnlineSessionPtr Sessions = OnlineSubsystem->GetSessionInterface();
			if (!Sessions.IsValid() || !Sessions->GetResolvedConnectString(SessionName, URL))
			{
				Warn("Failed to travel to session upon joining it");
				bJoinSuccessful = false;
			}

			JoinSessionComplete.Broadcast(SessionName, true);
		}
	}

	JoinSessionComplete.Broadcast(SessionName, bJoinSuccessful);

	if (bJoinSuccessful)
	{
		Log("Client is traveling.");

		APlayerController* const PlayerController = GetGameInstance()->GetFirstLocalPlayerController();
		PlayerController->ClientTravel(URL, TRAVEL_Absolute);
	}
}

UGameInstance* UPixoMultiplayerSubsystem::GetGameInstance()
{
	if (GEngine == nullptr)
	{
		Warn("GEngine is nullptr.");
		return nullptr;
	}

	UWorld* World = nullptr;

#if WITH_EDITOR
	UEditorEngine* EEngine = Cast<UEditorEngine>(GEngine);
	if (GIsEditor && EEngine != nullptr)
	{
#if ENGINE_MAJOR_VERSION >= 5
		// lets use PlayWorld during PIE/Simulate and regular world from editor otherwise, to draw debug information
		World = EEngine->PlayWorld != nullptr ? ToRawPtr(EEngine->PlayWorld) : EEngine->GetEditorWorldContext().World();
#else
		World = EEngine->PlayWorld != nullptr ? EEngine->PlayWorld : EEngine->GetEditorWorldContext().World();
#endif
	}
#endif

	if (!GIsEditor && World == nullptr && GEngine != nullptr)
	{
		Log("Not in editor. Getting world from GEngine!");
		World = GEngine->GetWorld();
	}

	// We've got a fallback here in the case that GEngine's world is null
	if (World == nullptr)
	{
		for (const FWorldContext& WorldContext : GEngine->GetWorldContexts())
		{
			if (WorldContext.WorldType == EWorldType::Game)
			{
				World = WorldContext.World();
				break;
			}
		}
	}

	if (World != nullptr)
	{
		return World->GetGameInstance();
	}

	Warn("World is nullptr.");

	return nullptr;
}

void UPixoMultiplayerSubsystem::OnEndSessionComplete(FName SessionName, bool bWasSuccessful)
{
	IOnlineSubsystem* OnlineSub = IOnlineSubsystem::Get();
	if (OnlineSub)
	{
		IOnlineSessionPtr Sessions = OnlineSub->GetSessionInterface();
		if (Sessions.IsValid())
		{
			Sessions->ClearOnStartSessionCompleteDelegate_Handle(OnStartSessionCompleteDelegateHandle);
			Sessions->ClearOnEndSessionCompleteDelegate_Handle(OnEndSessionCompleteDelegateHandle);
			Sessions->ClearOnDestroySessionCompleteDelegate_Handle(OnDestroySessionCompleteDelegateHandle);
		}
	}
}

void UPixoMultiplayerSubsystem::DestroySession()
{
	IOnlineSubsystem* OnlineSub = IOnlineSubsystem::Get();
	if (OnlineSub)
	{
		IOnlineSessionPtr Sessions = (OnlineSub != NULL) ? OnlineSub->GetSessionInterface() : NULL;
		if (Sessions.IsValid())
		{
			OnDestroySessionCompleteDelegateHandle = Sessions->AddOnDestroySessionCompleteDelegate_Handle(OnDestroySessionCompleteDelegate);
			Sessions->DestroySession(NAME_GameSession);
		}
	}
}

void UPixoMultiplayerSubsystem::OnDestroySessionComplete(FName SessionName, bool bWasSuccessful)
{
	IOnlineSubsystem* OnlineSub = IOnlineSubsystem::Get();
	if (OnlineSub)
	{
		IOnlineSessionPtr Sessions = OnlineSub->GetSessionInterface();
		if (Sessions.IsValid())
		{
			Sessions->ClearOnStartSessionCompleteDelegate_Handle(OnFindSessionsCompleteDelegateHandle);
			Sessions->ClearOnStartSessionCompleteDelegate_Handle(OnJoinSessionCompleteDelegateHandle);
			Sessions->ClearOnStartSessionCompleteDelegate_Handle(OnStartSessionCompleteDelegateHandle);
			Sessions->ClearOnEndSessionCompleteDelegate_Handle(OnEndSessionCompleteDelegateHandle);
			Sessions->ClearOnDestroySessionCompleteDelegate_Handle(OnDestroySessionCompleteDelegateHandle);
		}
	}
}

#undef Fatal
#undef Error
#undef Warn
#undef Log