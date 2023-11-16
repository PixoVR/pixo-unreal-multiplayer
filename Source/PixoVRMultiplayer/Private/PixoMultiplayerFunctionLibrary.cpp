// Fill out your copyright notice in the Description page of Project Settings.


#include "PixoMultiplayerFunctionLibrary.h"
#include "PixoMultiplayerSubsystem.h"


UPixoMultiplayerFunctionLibrary::UPixoMultiplayerFunctionLibrary()
{
}

bool UPixoMultiplayerFunctionLibrary::FindSessions(float InTimeoutInSeconds)
{
	return GEngine->GetEngineSubsystem<UPixoMultiplayerSubsystem>()->FindSessions(InTimeoutInSeconds);
}

//FFindSessionsComplete& UPixoMultiplayerFunctionLibrary::OnFindSessionsComplete()
//{
//	return GEngine->GetEngineSubsystem<UPixoMultiplayerSubsystem>()->FindSessionsComplete;
//}