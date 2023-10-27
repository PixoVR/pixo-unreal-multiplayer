// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#include "OnlineSessionAwareActor.h"
#include "MultiplayerPrivate.h"

#define Log(pmt, ...) UE_LOG(LogPixoVRMultiplayer, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogPixoVRMultiplayer, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPixoVRMultiplayer, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPixoVRMultiplayer, Fatal, TEXT(pmt), ##__VA_ARGS__)

// Sets default values
AOnlineSessionAwareActor::AOnlineSessionAwareActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	OnFindSessionsStartDelegate = FOnFindSessionsStartDelegate::CreateUObject(this, &AOnlineSessionAwareActor::HandleOnFindSessionsStart);
	OnFindSessionsCompleteDelegate = FOnFindSessionsCompleteDelegate::CreateUObject(this, &AOnlineSessionAwareActor::HandleOnFindSessionsComplete);
	OnCancelFindSessionsCompleteDelegate = FOnCancelFindSessionsCompleteDelegate::CreateUObject(this, &AOnlineSessionAwareActor::HandleOnCancelFindSessionsComplete);
	OnJoinSessionStartDelegate = FOnJoinSessionStartDelegate::CreateUObject(this, &AOnlineSessionAwareActor::HandleOnJoinSessionStart);
	OnJoinSessionCompleteDelegate = FOnJoinSessionCompleteDelegate::CreateUObject(this, &AOnlineSessionAwareActor::HandleOnJoinSessionComplete);
	OnStartSessionCompleteDelegate = FOnEndSessionCompleteDelegate::CreateUObject(this, &AOnlineSessionAwareActor::HandleOnStartSessionComplete);
	OnEndSessionCompleteDelegate = FOnEndSessionCompleteDelegate::CreateUObject(this, &AOnlineSessionAwareActor::HandleOnEndSessionComplete);
	OnDestroySessionCompleteDelegate = FOnDestroySessionCompleteDelegate::CreateUObject(this, &AOnlineSessionAwareActor::HandleOnDestroySessionComplete);
}

// Called when the game starts or when spawned
void AOnlineSessionAwareActor::BeginPlay()
{
	Super::BeginPlay();
	
	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		FString OnlineSubsystemName = OnlineSubsystem->GetSubsystemName().ToString();
		Log("Online subsystem is valid. Trying to get online subsystem of name %s.", *OnlineSubsystemName);
		IOnlineSessionPtr Session = OnlineSubsystem->GetSessionInterface();
		if (Session.IsValid())
		{
			Log("Session is valid.");
			Session->AddOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteDelegate);
			Session->AddOnCancelFindSessionsCompleteDelegate_Handle(OnCancelFindSessionsCompleteDelegate);
			Session->AddOnJoinSessionCompleteDelegate_Handle(OnJoinSessionCompleteDelegate);
			Session->AddOnStartSessionCompleteDelegate_Handle(OnStartSessionCompleteDelegate);
			Session->AddOnEndSessionCompleteDelegate_Handle(OnEndSessionCompleteDelegate);
			Session->AddOnDestroySessionCompleteDelegate_Handle(OnDestroySessionCompleteDelegate);

			FPVROnlineSessionPtr MultiplayerSession = StaticCastSharedPtr<FPVROnlineSession>(Session);
			if (MultiplayerSession.IsValid() && OnlineSubsystemName.Equals("pixovr", ESearchCase::Type::IgnoreCase))
			{
				Log("PixoVR Online Session is valid.");
				MultiplayerSession->AddOnFindSessionsStartDelegate_Handle(OnFindSessionsStartDelegate);
				MultiplayerSession->AddOnJoinSessionStartDelegate_Handle(OnJoinSessionStartDelegate);
			}
			else
			{
				Error("An online subsystem other than PixoVRMultiplayer is enabled. Please disable that before using this tool.");
			}
			Log("Done with MPSession.");
		}
		Log("Done with normal Session.");
	}
	Log("Done with online subsystem.");
}

void AOnlineSessionAwareActor::HandleOnFindSessionsComplete(bool bWasSuccessful)
{
	OnFindSessionsComplete(bWasSuccessful);
}

void AOnlineSessionAwareActor::HandleOnCancelFindSessionsComplete(bool bWasSuccessful)
{
	OnCancelFindSessionsComplete(bWasSuccessful);
}

void AOnlineSessionAwareActor::HandleOnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	OnJoinSessionComplete(SessionName, (EJoinSessionCompleteResult)Result);
}

void AOnlineSessionAwareActor::HandleOnStartSessionComplete(FName SessionName, bool bWasSuccessful)
{
	OnStartSessionComplete(SessionName, bWasSuccessful);
}

void AOnlineSessionAwareActor::HandleOnEndSessionComplete(FName SessionName, bool bWasSuccessful)
{
	OnEndSessionComplete(SessionName, bWasSuccessful);
}

void AOnlineSessionAwareActor::HandleOnDestroySessionComplete(FName SessionName, bool bWasSuccessful)
{
	OnDestroySessionComplete(SessionName, bWasSuccessful);
}

void AOnlineSessionAwareActor::HandleOnFindSessionsStart()
{
	OnFindSessionsStart();
}

void AOnlineSessionAwareActor::HandleOnJoinSessionStart()
{
	OnJoinSessionStart();
}

#undef Fatal
#undef Error
#undef Warn
#undef Log