// Copyright 2023 PixoVR Corp. All Rights Reserved.


#include "PMultiplayerSubsystem.h"
#include "GenericPlatform/GenericPlatformMisc.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "PVROnlineSession.h"
#include "PVROSubsystem.h"

#if WITH_EDITOR
#include "Editor/EditorEngine.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogPMultiplayerSubsystem, Log, All);

#define Log(pmt, ...)	UE_LOG(LogPMultiplayerSubsystem, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...)	UE_LOG(LogPMultiplayerSubsystem, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPMultiplayerSubsystem, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPMultiplayerSubsystem, Fatal, TEXT(pmt), ##__VA_ARGS__)

UPMultiplayerSubsystem::UPMultiplayerSubsystem()
	: UGameInstanceSubsystem(),
	bAutoJoinSession(true)
{
	OnFindSessionsCompleteDelegate = FOnFindSessionsCompleteDelegate::CreateUObject(this, &UPMultiplayerSubsystem::OnFindSessionsComplete);
	OnJoinSessionCompleteDelegate = FOnJoinSessionCompleteDelegate::CreateUObject(this, &UPMultiplayerSubsystem::OnJoinSessionComplete);
	OnEndSessionCompleteDelegate = FOnEndSessionCompleteDelegate::CreateUObject(this, &UPMultiplayerSubsystem::OnEndSessionComplete);
	OnDestroySessionCompleteDelegate = FOnDestroySessionCompleteDelegate::CreateUObject(this, &UPMultiplayerSubsystem::OnDestroySessionComplete);

	GConfig->GetBool(TEXT("/Script/PixoVRMultiplayer.PMultiplayerSettings"), TEXT("bIsMultiplayerEnabled"), bMultiplayerEnabled, GGameIni);
}

void UPMultiplayerSubsystem::SetUserInfo(FString InUserName, int InUserOrgId)
{
	if (IOnlineSubsystem* const OnlineSubsystem = IOnlineSubsystem::Get())
	{
		FPVROSubsystem* PVROSubsystem = (FPVROSubsystem*)OnlineSubsystem;
		if (PVROSubsystem)
		{
			PVROSubsystem->SetUserInfo(InUserName, InUserOrgId);
		}
	}
}

void UPMultiplayerSubsystem::SetModuleInfo(int InModuleId, FString InModuleVersion)
{
	if (IOnlineSubsystem* const OnlineSubsystem = IOnlineSubsystem::Get())
	{
		FPVROSubsystem* PVROSubsystem = (FPVROSubsystem*)OnlineSubsystem;
		if (PVROSubsystem)
		{
			PVROSubsystem->SetModuleInfo(InModuleId, InModuleVersion);
		}
	}
}

bool UPMultiplayerSubsystem::FindSessions(float InTimeoutInSeconds, int InOrgId, int InModuleId, FString InUserName, FString InModuleVersion)
{
	if (CurrentSearch.IsValid())
	{
		if (CurrentSearch->SearchState == EOnlineAsyncTaskState::InProgress)
		{
			Log("Already searching for a session.");
			return false;
		}
	}

	UGameInstance* GameInstance = GetWorld()->GetGameInstance();

	if (GameInstance)
	{
		if (!IOnlineSubsystem::IsLoaded())
		{
			Warn("Online Subsystem not loaded.");
		}

		Log("Found game instance.");
		if (IOnlineSubsystem* const OnlineSubsystem = IOnlineSubsystem::Get())
		{
			Log("Got the online subsystem.");
			IOnlineSessionPtr Session = OnlineSubsystem->GetSessionInterface();
			if (Session.IsValid())
			{
				Log("We have a valid session.");
				CurrentSearch = MakeShareable(new FOnlineSessionSearch());
				CurrentSearch->QuerySettings.Set(FName(TEXT("OrgID")), InOrgId, EOnlineComparisonOp::Equals);
				CurrentSearch->QuerySettings.Set(FName(TEXT("ModuleID")), InModuleId, EOnlineComparisonOp::Equals);
				CurrentSearch->QuerySettings.Set(FName(TEXT("UserName")), InUserName, EOnlineComparisonOp::Equals);
				CurrentSearch->QuerySettings.Set(FName(TEXT("ModuleVersion")), InModuleVersion, EOnlineComparisonOp::Equals);
				CurrentSearch->TimeoutInSeconds = InTimeoutInSeconds;

				TSharedRef<FOnlineSessionSearch> CurrentSearchReference = CurrentSearch.ToSharedRef();

				OnFindSessionsCompleteDelegateHandle = Session->AddOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteDelegate);

				ULocalPlayer* const Player = GameInstance->GetFirstGamePlayer();
				return Session->FindSessions(*Player->GetPreferredUniqueNetId().GetUniqueNetId(), CurrentSearchReference);
			}
		}
	}

	Warn("No suitable Online Subsystem is available.");
	return false;
}

void UPMultiplayerSubsystem::OnFindSessionsComplete(bool bWasSuccessful)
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

bool UPMultiplayerSubsystem::JoinFirstSession()
{
	if (CurrentSearch->SearchResults.Num() > 0)
	{
		return JoinSession(CurrentSearch->SearchResults[0]);
	}

	return false;
}

bool UPMultiplayerSubsystem::JoinSession(const FOnlineSessionSearchResult& SearchResult)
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

void UPMultiplayerSubsystem::OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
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

UGameInstance* UPMultiplayerSubsystem::GetGameInstance()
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
		// lets use PlayWorld during PIE/Simulate and regular world from editor otherwise, to draw debug information
		World = EEngine->PlayWorld != nullptr ? ToRawPtr(EEngine->PlayWorld) : EEngine->GetEditorWorldContext().World();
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

void UPMultiplayerSubsystem::OnEndSessionComplete(FName SessionName, bool bWasSuccessful)
{

}

void UPMultiplayerSubsystem::OnDestroySessionComplete(FName SessionName, bool bWasSuccessful)
{

}

#undef Fatal
#undef Error
#undef Warn
#undef Log