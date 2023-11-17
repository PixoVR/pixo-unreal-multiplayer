// Fill out your copyright notice in the Description page of Project Settings.


#include "PixoMultiplayerFunctionLibrary.h"
#include "PixoMultiplayerSubsystem.h"


UPixoMultiplayerFunctionLibrary::UPixoMultiplayerFunctionLibrary()
{
}

bool UPixoMultiplayerFunctionLibrary::FindSessions(float InTimeoutInSeconds, bool bAutoJoinSession)
{
	UPixoMultiplayerSubsystem* MultiplayerSubsystem = GEngine->GetEngineSubsystem<UPixoMultiplayerSubsystem>();
	MultiplayerSubsystem->bAutoJoinSession = bAutoJoinSession;
	return MultiplayerSubsystem->FindSessions(InTimeoutInSeconds);
}

bool UPixoMultiplayerFunctionLibrary::JoinFirstSession()
{
	UPixoMultiplayerSubsystem* MultiplayerSubsystem = GEngine->GetEngineSubsystem<UPixoMultiplayerSubsystem>();
	return MultiplayerSubsystem->JoinFirstSession();
}

void UPixoMultiplayerFunctionLibrary::DestroySession()
{
	GEngine->GetEngineSubsystem<UPixoMultiplayerSubsystem>()->DestroySession();
}

FString UPixoMultiplayerFunctionLibrary::GetNetworkVersion()
{
	return GEngine->GetEngineSubsystem<UPixoMultiplayerSubsystem>()->GetNetworkVersion();
}