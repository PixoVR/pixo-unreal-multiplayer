// Copyright 2023 PixoVR Corp. All Rights Reserved.


#include "PixoMultiplayerSubsystem.h"
#include "GenericPlatform/GenericPlatformMisc.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "PVROnlineSession.h"
#include "PVROSubsystem.h"
#include "ApexSDKLibrary.h"
#include "Misc/SecureHash.h"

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

	GConfig->GetBool(TEXT("/Script/PixoVRMultiplayerEditor.PMultiplayerSettings"), TEXT("bIsMultiplayerEnabled"), bMultiplayerEnabled, GGameIni);
	GConfig->GetString(TEXT("/Script/PixoVRMultiplayerEditor.PMultiplayerSettings"), TEXT("ServerMatchVersion"), NetworkVersion, GGameIni);
	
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

	FNetworkVersion::InvalidateNetworkChecksum();
	FNetworkVersion::GetLocalNetworkVersionOverride.BindUObject(this, &UPixoMultiplayerSubsystem::GetNetworkOverrideVersion);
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
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		LogToAndroidFunction = FJavaWrapper::FindMethod(Env, FJavaWrapper::GameActivityClassID, "AndroidThunkJava_LogToAndroid", "(ILjava/lang/String;)V", false);
	}
#endif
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
#if WITH_EDITOR
			if (bFirstFindCalled)
			{
				Log("Already searching for a session.");
				return false;
			}
			else
			{
				Log("Clearing current search in FindSessions.");
				CurrentSearch = nullptr;
			}
#else
			Log("Already searching for a session.");
			return false;
#endif
		}

	}


	UWorld* World = WorldContextObject->GetWorld();

	check(World);
	UGameInstance* GameInstance = World->GetGameInstance();


	FString AuthenticationToken = UApexSDKLibrary::GetAuthToken(WorldContextObject);
	FUserSessionData UserData;

	if (!UApexSDKLibrary::GetCurrentUser(WorldContextObject, UserData))
	{
		Log("No user logged in.");
		return false;
	}
	GEngine->AddOnScreenDebugMessage(-1, 60.0f, FColor::Green, FString::Printf(TEXT("Found a valid user and got their auth token.")));

	int OrgId = UserData.OrgId;
	int ModuleId = UApexSDKLibrary::GetModuleId(WorldContextObject);
	FString UserName = UserData.FirstName + TEXT(" ") + UserData.LastName;
	FString ModuleVersion = UApexSDKLibrary::GetModuleVersion(WorldContextObject);

	if (GameInstance)
	{
		GEngine->AddOnScreenDebugMessage(-1, 60.0f, FColor::Cyan, FString::Printf(TEXT("Valid game instance.")));

		if (!IOnlineSubsystem::IsLoaded())
		{
			Warn("Online Subsystem not loaded.");
		}

		// We can remove this to make it optional.
		DestroySession();

		Log("Found game instance.");
		if (IOnlineSubsystem* const OnlineSubsystem = IOnlineSubsystem::Get())
		{
			GEngine->AddOnScreenDebugMessage(-1, 60.0f, FColor::Blue, FString::Printf(TEXT("Valid online subsystem.")));

			Log("Got the online subsystem.");
			IOnlineSessionPtr Session = OnlineSubsystem->GetSessionInterface();
			if (Session.IsValid())
			{
				GEngine->AddOnScreenDebugMessage(-1, 60.0f, FColor::Purple, FString::Printf(TEXT("Valid online session found.")));
				Log("We have a valid session.");
				CurrentSearch = MakeShareable(new FOnlineSessionSearch());
				CurrentSearch->QuerySettings.Set(FName(TEXT("OrgID")), OrgId, EOnlineComparisonOp::Equals);
				CurrentSearch->QuerySettings.Set(FName(TEXT("ModuleID")), ModuleId, EOnlineComparisonOp::Equals);
				CurrentSearch->QuerySettings.Set(FName(TEXT("UserName")), UserName, EOnlineComparisonOp::Equals);
				CurrentSearch->QuerySettings.Set(FName(TEXT("ModuleVersion")), ModuleVersion, EOnlineComparisonOp::Equals);
				CurrentSearch->QuerySettings.Set(FName(TEXT("UserKey")), AuthenticationToken, EOnlineComparisonOp::Equals);
				CurrentSearch->QuerySettings.Set(FName(TEXT("ServerVersion")), NetworkVersion, EOnlineComparisonOp::Equals);
				CurrentSearch->TimeoutInSeconds = InTimeoutInSeconds;

#if WITH_EDITOR
				bFirstFindCalled = true;
#endif

				TSharedRef<FOnlineSessionSearch> CurrentSearchReference = CurrentSearch.ToSharedRef();
				GEngine->AddOnScreenDebugMessage(-1, 60.0f, FColor::Red, FString::Printf(TEXT("Got the current search reference.")));

				OnFindSessionsCompleteDelegateHandle = Session->AddOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteDelegate);

				ULocalPlayer* const Player = GameInstance->GetFirstGamePlayer();
				GEngine->AddOnScreenDebugMessage(-1, 60.0f, FColor::Yellow, FString::Printf(TEXT("Finding sessions...")));
				return Session->FindSessions(*Player->GetPreferredUniqueNetId().GetUniqueNetId(), CurrentSearchReference);
			}
		}
	}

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
	if (CurrentSearch == nullptr)
	{
		Error("Joining the first session failed because there were no sessions to join.");
		return false;
	}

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
			Log("Clearing current search after join session.");
			CurrentSearch = nullptr;
		}
	}

	return bResult;
}

void UPixoMultiplayerSubsystem::OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	bool bJoinSuccessful = false;
	FString URL;
	if(Result == EOnJoinSessionCompleteResult::Success)
	{
		IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
		if(OnlineSubsystem)
		{
			bJoinSuccessful = true;

			IOnlineSessionPtr Sessions = OnlineSubsystem->GetSessionInterface();
			if(!Sessions.IsValid() || !Sessions->GetResolvedConnectString(SessionName, URL))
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

void UPixoMultiplayerSubsystem::LogToAndroid(int Severity, const FString& Text)
{
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		auto JavaLogText = FJavaHelper::ToJavaString(Env, Text);
		FJavaWrapper::CallVoidMethod(Env, FJavaWrapper::GameActivityThis, LogToAndroidFunction, Severity, *JavaLogText);
	}
#endif
}

#undef Fatal
#undef Error
#undef Warn
#undef Log