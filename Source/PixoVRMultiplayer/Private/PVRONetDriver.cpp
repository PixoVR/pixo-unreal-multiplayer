// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#include "PVRONetDriver.h"
#include "OnlineSubsystemNames.h"
#include "OnlineSubsystem.h"
#include "SocketSubsystem.h"
#include "PVROPrivate.h"

UPVRONetDriver::UPVRONetDriver(const FObjectInitializer& ObjectInitializer) :
	Super(ObjectInitializer)
{
}

void UPVRONetDriver::PostInitProperties()
{
	Super::PostInitProperties();
}

bool UPVRONetDriver::IsAvailable() const
{
	return Super::IsAvailable();
}

ISocketSubsystem* UPVRONetDriver::GetSocketSubsystem()
{
	return Super::GetSocketSubsystem();
}

bool UPVRONetDriver::InitBase(bool bInitAsClient, FNetworkNotify* InNotify, const FURL& URL, bool bReuseAddressAndPort, FString& Error)
{
	return UIpNetDriver::InitBase(bInitAsClient, InNotify, URL, bReuseAddressAndPort, Error);
}

bool UPVRONetDriver::InitConnect(FNetworkNotify* InNotify, const FURL& ConnectURL, FString& Error)
{
	return Super::InitConnect(InNotify, ConnectURL, Error);
}

bool UPVRONetDriver::InitListen(FNetworkNotify* InNotify, FURL& ListenURL, bool bReuseAddressAndPort, FString& Error)
{
	return Super::InitListen(InNotify, ListenURL, bReuseAddressAndPort, Error);
}

void UPVRONetDriver::Shutdown()
{
	Super::Shutdown();
}

bool UPVRONetDriver::IsNetResourceValid()
{
	return Super::IsNetResourceValid();
}
