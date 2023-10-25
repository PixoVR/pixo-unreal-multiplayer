// Copyright(c) 2019 PixoVR, LLC. All Rights Reserved.


#include "OnlineSessionAwareComponent.h"
#include "MultiplayerPrivate.h"

#define Log(pmt, ...) UE_LOG(LogPixoVRMultiplayer, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogPixoVRMultiplayer, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogPixoVRMultiplayer, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogPixoVRMultiplayer, Fatal, TEXT(pmt), ##__VA_ARGS__)

// Sets default values for this component's properties
UOnlineSessionAwareComponent::UOnlineSessionAwareComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	OnFindSessionsStartDelegate = FOnFindSessionsStartDelegate::CreateUObject(this, &UOnlineSessionAwareComponent::HandleOnFindSessionsStart);
	OnFindSessionsCompleteDelegate = FOnFindSessionsCompleteDelegate::CreateUObject(this, &UOnlineSessionAwareComponent::HandleOnFindSessionsComplete);
	OnCancelFindSessionsCompleteDelegate = FOnCancelFindSessionsCompleteDelegate::CreateUObject(this, &UOnlineSessionAwareComponent::HandleOnCancelFindSessionsComplete);
	OnJoinSessionStartDelegate = FOnJoinSessionStartDelegate::CreateUObject(this, &UOnlineSessionAwareComponent::HandleOnJoinSessionStart);
	OnJoinSessionCompleteDelegate = FOnJoinSessionCompleteDelegate::CreateUObject(this, &UOnlineSessionAwareComponent::HandleOnJoinSessionComplete);
	OnStartSessionCompleteDelegate = FOnEndSessionCompleteDelegate::CreateUObject(this, &UOnlineSessionAwareComponent::HandleOnStartSessionComplete);
	OnEndSessionCompleteDelegate = FOnEndSessionCompleteDelegate::CreateUObject(this, &UOnlineSessionAwareComponent::HandleOnEndSessionComplete);
	OnDestroySessionCompleteDelegate = FOnDestroySessionCompleteDelegate::CreateUObject(this, &UOnlineSessionAwareComponent::HandleOnDestroySessionComplete);
}


// Called when the game starts
void UOnlineSessionAwareComponent::BeginPlay()
{
	Log("Begin Play");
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

void UOnlineSessionAwareComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Log("End Play");
	Super::EndPlay(EndPlayReason);

	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		FString OnlineSubsystemName = OnlineSubsystem->GetSubsystemName().ToString();
		Log("Online subsystem is valid. Trying to get online subsystem of name %s.", *OnlineSubsystemName);
		IOnlineSessionPtr Session = OnlineSubsystem->GetSessionInterface();
		if (Session.IsValid())
		{
			Log("Session is valid.");
			Session->ClearOnFindSessionsCompleteDelegates(this);
			Session->ClearOnCancelFindSessionsCompleteDelegates(this);
			Session->ClearOnJoinSessionCompleteDelegates(this);
			Session->ClearOnStartSessionCompleteDelegates(this);
			Session->ClearOnEndSessionCompleteDelegates(this);
			Session->ClearOnDestroySessionCompleteDelegates(this);

			FPVROnlineSessionPtr MultiplayerSession = StaticCastSharedPtr<FPVROnlineSession>(Session);
			if (MultiplayerSession.IsValid() && OnlineSubsystemName.Equals("pixovr", ESearchCase::Type::IgnoreCase))
			{
				Log("PixoVR Online Session is valid.");
				MultiplayerSession->ClearOnFindSessionsStartDelegates(this);
				MultiplayerSession->ClearOnJoinSessionStartDelegates(this);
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

void UOnlineSessionAwareComponent::BeginDestroy()
{
	Log("Begin Destroy");
	Super::BeginDestroy();

	IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get();
	if (OnlineSubsystem)
	{
		FString OnlineSubsystemName = OnlineSubsystem->GetSubsystemName().ToString();
		Log("Online subsystem is valid. Trying to get online subsystem of name %s.", *OnlineSubsystemName);
		IOnlineSessionPtr Session = OnlineSubsystem->GetSessionInterface();
		if (Session.IsValid())
		{
			Log("Session is valid.");
			Session->ClearOnFindSessionsCompleteDelegates(this);
			Session->ClearOnCancelFindSessionsCompleteDelegates(this);
			Session->ClearOnJoinSessionCompleteDelegates(this);
			Session->ClearOnStartSessionCompleteDelegates(this);
			Session->ClearOnEndSessionCompleteDelegates(this);
			Session->ClearOnDestroySessionCompleteDelegates(this);

			FPVROnlineSessionPtr MultiplayerSession = StaticCastSharedPtr<FPVROnlineSession>(Session);
			if (MultiplayerSession.IsValid() && OnlineSubsystemName.Equals("pixovr", ESearchCase::Type::IgnoreCase))
			{
				Log("PixoVR Online Session is valid.");
				MultiplayerSession->ClearOnFindSessionsStartDelegates(this);
				MultiplayerSession->ClearOnJoinSessionStartDelegates(this);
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

void UOnlineSessionAwareComponent::HandleOnFindSessionsComplete(bool bWasSuccessful)
{
	OnFindSessionsComplete.Broadcast(bWasSuccessful);
}

void UOnlineSessionAwareComponent::HandleOnCancelFindSessionsComplete(bool bWasSuccessful)
{
	OnCancelFindSessionsComplete.Broadcast(bWasSuccessful);
}

void UOnlineSessionAwareComponent::HandleOnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	OnJoinSessionComplete.Broadcast(SessionName, (EJoinSessionCompleteResult)Result);
}

void UOnlineSessionAwareComponent::HandleOnStartSessionComplete(FName SessionName, bool bWasSuccessful)
{
	OnStartSessionComplete.Broadcast(SessionName, bWasSuccessful);
}

void UOnlineSessionAwareComponent::HandleOnEndSessionComplete(FName SessionName, bool bWasSuccessful)
{
	OnEndSessionComplete.Broadcast(SessionName, bWasSuccessful);
}

void UOnlineSessionAwareComponent::HandleOnDestroySessionComplete(FName SessionName, bool bWasSuccessful)
{
	OnDestroySessionComplete.Broadcast(SessionName, bWasSuccessful);
}

void UOnlineSessionAwareComponent::HandleOnFindSessionsStart()
{
	OnFindSessionsStart.Broadcast();
}

void UOnlineSessionAwareComponent::HandleOnJoinSessionStart()
{
	OnJoinSessionStart.Broadcast();
}

#undef Fatal
#undef Error
#undef Warn
#undef Log