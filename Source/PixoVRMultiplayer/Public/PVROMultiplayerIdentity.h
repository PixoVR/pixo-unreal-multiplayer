// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/CoreOnline.h"
#include "PVROMultiplayerSessionInfo.h"
#include "Interfaces/OnlineIdentityInterface.h"

class FPVROSubsystem;

class FPVROUserAccount : public FUserOnlineAccount
{
public:

	// FOnlineUser
	
	virtual TSharedRef<const FUniqueNetId> GetUserId() const override { return UserIdPtr; }
	virtual FString GetRealName() const override { return UserName; }
	virtual FString GetDisplayName(const FString& Platform = FString()) const override  { return UserName; }
	virtual bool GetUserAttribute(const FString& AttrName, FString& OutAttrValue) const override;
	virtual bool SetUserAttribute(const FString& AttrName, const FString& AttrValue) override;

	// FUserOnlineAccount

	virtual FString GetAccessToken() const override { return TEXT("DummyAuthTicket"); }
	virtual bool GetAuthAttribute(const FString& AttrName, FString& OutAttrValue) const override;

	// FPVROUserAccount

	FPVROUserAccount(const FString& InUserId = TEXT(""))
		: UserIdPtr(new FUniqueNetIdPixoVR(InUserId)),
			UserName(TEXT("PVRODisplayName"))
	{ }

	virtual ~FPVROUserAccount()
	{
	}

	/** User Id represented as a FUniqueNetId */
	TSharedRef<const FUniqueNetId> UserIdPtr;

	/** Additional key/value pair data related to auth */
	TMap<FString, FString> AdditionalAuthData;

	/** Additional key/value pair data related to user attribution */
	TMap<FString, FString> UserAttributes;

	FString UserName;
};

class FPVROIdentity : public IOnlineIdentity
{
public:

	// IOnlineIdentity

	virtual bool Login(int32 LocalUserNum, const FOnlineAccountCredentials& AccountCredentials) override;
	virtual bool Logout(int32 LocalUserNum) override;
	virtual bool AutoLogin(int32 LocalUserNum) override;
	virtual TSharedPtr<FUserOnlineAccount> GetUserAccount(const FUniqueNetId& UserId) const override;
	virtual TArray<TSharedPtr<FUserOnlineAccount> > GetAllUserAccounts() const override;
	virtual TSharedPtr<const FUniqueNetId> GetUniquePlayerId(int32 LocalUserNum) const override;
	virtual TSharedPtr<const FUniqueNetId> CreateUniquePlayerId(uint8* Bytes, int32 Size) override;
	virtual TSharedPtr<const FUniqueNetId> CreateUniquePlayerId(const FString& Str) override;
	virtual ELoginStatus::Type GetLoginStatus(int32 LocalUserNum) const override;
	virtual ELoginStatus::Type GetLoginStatus(const FUniqueNetId& UserId) const override;
	virtual FString GetPlayerNickname(int32 LocalUserNum) const override;
	virtual FString GetPlayerNickname(const FUniqueNetId& UserId) const override;
	virtual FString GetAuthToken(int32 LocalUserNum) const override;
	virtual void RevokeAuthToken(const FUniqueNetId& UserId, const FOnRevokeAuthTokenCompleteDelegate& Delegate) override;
	virtual void GetUserPrivilege(const FUniqueNetId& UserId, EUserPrivileges::Type Privilege, const FOnGetUserPrivilegeCompleteDelegate& Delegate) override;
	virtual FPlatformUserId GetPlatformUserIdFromUniqueNetId(const FUniqueNetId& UniqueNetId) const override;
	virtual FString GetAuthType() const override;

	virtual void SetPlayerNickname(int32 LocalUserNum, const FString PlayerNickname);
	virtual void SetPlayerNickname(const FUniqueNetId& UserId, const FString PlayerNickname);

	// FPVROIdentity

	/**
	 * Constructor
	 *
	 * @param InSubsystem online subsystem being used
	 */
	FPVROIdentity(FPVROSubsystem* InSubsystem);

	/**
	 * Destructor
	 */
	virtual ~FPVROIdentity();

private:

	/**
	 * Should use the initialization constructor instead
	 */
	FPVROIdentity() = delete;

	/** Cached pointer to owning subsystem */
	FPVROSubsystem* Subsystem;

	/** Ids mapped to locally registered users */
	TMap<int32, TSharedPtr<const FUniqueNetId>> UserIds;

	/** Ids mapped to locally registered users */
	TMap<FUniqueNetIdPixoVR, TSharedRef<FPVROUserAccount>> UserAccounts;
};

typedef TSharedPtr<FPVROIdentity, ESPMode::ThreadSafe> FPVROIdentityPtr;
