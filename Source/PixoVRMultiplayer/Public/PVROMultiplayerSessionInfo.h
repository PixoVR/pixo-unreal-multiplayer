// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "OnlineSubsystemTypes.h"
#include "IPAddress.h"
#include "PVROPackage.h"

class FPVROSubsystem;

#ifndef PVR_MP_SUBSYSTEM
#define PVR_MP_SUBSYSTEM FName(TEXT("PIXOVR"))
#endif

// from OnlineSubsystemTypes.h
TEMP_UNIQUENETIDSTRING_SUBCLASS(FUniqueNetIdPixoVR, PVR_MP_SUBSYSTEM);

#if UNREAL_MAJOR_VERSION < 5
typedef TSharedPtr<const FUniqueNetId> FUniqueNetIdPtr;
typedef TSharedPtr<const FUniqueNetIdPixoVR> FUniqueNetIdPixoVRPtr;
#endif

#ifndef PVRO_SUCCESS
#define PVRO_SUCCESS 0
#endif

#ifndef PVRO_FAIL
#define PVRO_FAIL (uint32)-1
#endif

#ifndef PVRO_IO_PENDING
#define PVRO_IO_PENDING 997
#endif

/** 
 * Implementation of session information
 */
class FPVROSessionInfo : public FOnlineSessionInfo
{
protected:

#if UNREAL_MAJOR_VERSION == 4
	/** Hidden on purpose */
	FPVROSessionInfo(const FPVROSessionInfo& Src)
	{
	}

	/** Hidden on purpose */
	FPVROSessionInfo& operator=(const FPVROSessionInfo& Src)
	{
		return *this;
	}
#endif

PACKAGE_SCOPE:

	/** Constructor */
	FPVROSessionInfo();

	/** 
	 * Initialize a PixoVR session info with the address of this machine
	 * and an id for the session
	 */
	void Init(const FPVROSubsystem& Subsystem);

	/** The ip & port that the host is listening on (valid for LAN/GameServer) */
	TSharedPtr<class FInternetAddr> HostAddr;
	/** Unique Id for this session */
	FUniqueNetIdPixoVR SessionId;

public:

	virtual ~FPVROSessionInfo() {}

 	bool operator==(const FPVROSessionInfo& Other) const
 	{
 		return false;
 	}

	virtual const uint8* GetBytes() const override
	{
		return nullptr;
	}

	virtual int32 GetSize() const override
	{
		return sizeof(uint64) + sizeof(TSharedPtr<class FInternetAddr>);
	}

	virtual bool IsValid() const override
	{
		// LAN case
		return HostAddr.IsValid() && HostAddr->IsValid();
	}

	virtual FString ToString() const override
	{
		return SessionId.ToString();
	}

	virtual FString ToDebugString() const override
	{
		return FString::Printf(TEXT("HostIP: %s SessionId: %s"), 
			HostAddr.IsValid() ? *HostAddr->ToString(true) : TEXT("INVALID"), 
			*SessionId.ToDebugString());
	}

	virtual const FUniqueNetId& GetSessionId() const override
	{
		return SessionId;
	}
};
