// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#if ENGINE_MAJOR_VERSION >= 5
#include "Online/CoreOnline.h"
#else
#include "UObject/CoreOnline.h"
#endif
#include "PVROMultiplayerSessionInfo.h"
#include "Interfaces/OnlineIdentityInterface.h"

class FPVROSubsystem;

class FPVROUserAccount : public FUserOnlineAccount
{
public:

	// FOnlineUser
	
	virtual TSharedRef<const FUniqueNetId> GetUserId() const override { return UserIdPtr.ToSharedRef(); }
	virtual FString GetRealName() const override { return UserName; }
	virtual FString GetDisplayName(const FString& Platform = FString()) const override  { return UserName; }
	virtual bool GetUserAttribute(const FString& AttrName, FString& OutAttrValue) const override;
	virtual bool SetUserAttribute(const FString& AttrName, const FString& AttrValue) override;

	// FUserOnlineAccount

	virtual FString GetAccessToken() const override { return TEXT("DummyAuthTicket"); }
	virtual bool GetAuthAttribute(const FString& AttrName, FString& OutAttrValue) const override;

	// FPVROUserAccount

	FPVROUserAccount(const FString& InUserId = TEXT(""))
#if ENGINE_MAJOR_VERSION >= 5
 		:	UserIdPtr(FUniqueNetIdPixoVR::Create(InUserId)),
#else
		:	UserIdPtr(new FUniqueNetIdPixoVR(InUserId)),
#endif
			UserName(TEXT("PVRODisplayName"))
	{ }

	virtual ~FPVROUserAccount()
	{
	}

	/** User Id represented as a FUniqueNetId */
	FUniqueNetIdPtr UserIdPtr;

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
	virtual FUniqueNetIdPtr GetUniquePlayerId(int32 LocalUserNum) const override;
	virtual FUniqueNetIdPtr CreateUniquePlayerId(uint8* Bytes, int32 Size) override;
	virtual FUniqueNetIdPtr CreateUniquePlayerId(const FString& Str) override;
	virtual ELoginStatus::Type GetLoginStatus(int32 LocalUserNum) const override;
	virtual ELoginStatus::Type GetLoginStatus(const FUniqueNetId& UserId) const override;
	virtual FString GetPlayerNickname(int32 LocalUserNum) const override;
	virtual FString GetPlayerNickname(const FUniqueNetId& UserId) const override;
	virtual FString GetAuthToken(int32 LocalUserNum) const override;
	virtual void RevokeAuthToken(const FUniqueNetId& UserId, const FOnRevokeAuthTokenCompleteDelegate& Delegate) override;
#if ENGINE_MAJOR_VERSION >= 5 && ENGINE_MINOR_VERSION >= 4
	virtual void GetUserPrivilege(const FUniqueNetId& UserId, EUserPrivileges::Type Privilege, const FOnGetUserPrivilegeCompleteDelegate& Delegate, EShowPrivilegeResolveUI ShowResolveUI = EShowPrivilegeResolveUI::Default) override;
#else
	virtual void GetUserPrivilege(const FUniqueNetId& UserId, EUserPrivileges::Type Privilege, const FOnGetUserPrivilegeCompleteDelegate& Delegate) override;
#endif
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
	TMap<int32, FUniqueNetIdPtr> UserIds;

	/** Ids mapped to locally registered users */
	TMap<FUniqueNetIdPixoVR, TSharedRef<FPVROUserAccount>> UserAccounts;
};

typedef TSharedPtr<FPVROIdentity, ESPMode::ThreadSafe> FPVROIdentityPtr;
