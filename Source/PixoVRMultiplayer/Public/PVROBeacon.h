// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "OnlineSubsystemTypes.h"
#include "OnlineDelegateMacros.h"
#include "Misc/ConfigCacheIni.h"
#if ENGINE_MAJOR_VERSION >= 5
#include "Online/LANBeacon.h"
#endif

#define PIXOVR_BEACON_PACKET_VERSION (uint8)10
#define PIXOVR_BEACON_PACKET_HEADER_SIZE 16
#define PIXOVR_SERVER_QUERY1 (uint8)'S'
#define PIXOVR_SERVER_QUERY2 (uint8)'Q'
#define PIXOVR_SERVER_RESPONSE1 (uint8)'S'
#define PIXOVR_SERVER_RESPONSE2 (uint8)'R'

class FInternetAddr;
class FNboSerializeToBuffer;

DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnValidQueryPacket, uint8*, int32, uint64);
typedef FOnValidQueryPacket::FDelegate FOnValidQueryPacketDelegate;

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnValidResponsePacket, uint8*, int32);
typedef FOnValidResponsePacket::FDelegate FOnValidResponsePacketDelegate;

DECLARE_MULTICAST_DELEGATE(FOnSearchingTimeout);
typedef FOnSearchingTimeout::FDelegate FOnSearchingTimeoutDelegate;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnPortChanged, int32);
typedef FOnPortChanged::FDelegate FOnPortChangedDelegate;

/**
 * Class responsible for sending/receiving UDP broadcasts for LAN match discovery
 */
class PIXOVRMULTIPLAYER_API FPVROBeacon
{
	/** Builds the broadcast address and caches it */
	TSharedPtr<class FInternetAddr> BroadcastAddr;
	/** The socket to listen for requests on */
	class FSocket* ListenSocket;
	/** The address in bound requests come in on */
	TSharedPtr<class FInternetAddr> ListenAddr;
	/** Temporary address when receiving packets*/
	TSharedRef<class FInternetAddr> SockAddr;

public:
	/** Sets the broadcast address for this object */
	FPVROBeacon();

	/** Frees the broadcast socket */
	virtual ~FPVROBeacon();

	/** Return true if there is a valid ListenSocket */
	bool IsListenSocketValid() const;

	/**
	 * Initializes the socket
	 *
	 * @param Port the port to listen on
	 *
	 * @return true if both socket was created successfully, false otherwise
	 */
	bool Init(int32 Port);

	/**
	 * Initializes the socket for host in online connection
	 *
	 * @param Port the port to listen on
	 *
	 * @return true if both socket was created successfully, false otherwise
	 */
	bool InitHost(int32 Port);

	/**
	* Initializes the socket for the client in online connection
	*
	* @param IP the address to connect to
	* @param Port the port to connect to
	* @param ListenPort the port to listen on
	*
	* @return true if both socket was created successfully, false otherwise
	*/
	bool InitClient(int32 IP, int32 Port, int32 ListenPort);

	/**
	 * Called to poll the socket for pending data. Any data received is placed
	 * in the specified packet buffer
	 *
	 * @param PacketData the buffer to get the socket's packet data
	 * @param BufferSize the size of the packet buffer
	 *
	 * @return the number of bytes read (0 if none or an error)
	 */
	int32 ReceivePacket(uint8* PacketData, int32 BufferSize);

	/**
	 * Uses the cached broadcast address to send packet to a subnet
	 *
	 * @param Packet the packet to send
	 * @param Length the size of the packet to send
	 */
	bool BroadcastPacket(uint8* Packet, int32 Length);

	/**
	* Uses the cached socket address to send packet to a subnet
	*
	* @param Packet the packet to send
	* @param Length the size of the packet to send
	*/
	bool BroadcastPacketFromSocket(uint8* Packet, int32 Length);
	
	DEFINE_ONLINE_DELEGATE_ONE_PARAM(OnPortChanged, int32);
};

#define PIXOVR_ANNOUNCE_PORT 14001
#define PIXOVR_UNIQUE_ID 9999
#define PIXOVR_QUERY_TIMEOUT 5
#define PIXOVR_PLATFORMMASK 0xffffffff

/**
 *	Encapsulate functionality related to LAN and Internet broadcast data
 */
class PIXOVRMULTIPLAYER_API FPVROSession
{
protected:
	/**
	 * Determines if the packet header is valid or not
	 *
	 * @param Packet the packet data to check
	 * @param Length the size of the packet buffer
	 * @param ClientNonce the nonce to check against 
	 *
	 * @return true if the header is valid, false otherwise
	 */
	bool IsValidLanQueryPacket(const uint8* Packet, uint32 Length, uint64& ClientNonce);

	/**
	 * Determines if the packet header is valid or not
	 *
	 * @param Packet the packet data to check
	 * @param Length the size of the packet buffer
	 *
	 * @return true if the header is valid, false otherwise
	 */
	bool IsValidLanResponsePacket(const uint8* Packet, uint32 Length);

public:

	/** Port to listen on for LAN queries/responses */
	int32 LanAnnouncePort;

	int32 HostSessionAddress;

	int32 HostSessionPort;

	int32 ClientSessionPort;

	bool IsLANMatch;

	/** Unique id to keep UE3 games from seeing each others' LAN packets */
	int32 LanGameUniqueId;

	/** Mask containing which platforms can cross communicate */
	int32 LanPacketPlatformMask;

	/** The amount of time to wait before timing out a LAN query request */
	float LanQueryTimeout;

	/** LAN beacon for packet broadcast */
	class FPVROBeacon* LanBeacon;

	/** State of the LAN beacon */
	ELanBeaconState::Type LanBeaconState;

	/** Used by a client to uniquely identify itself during LAN match discovery */
	uint64 LanNonce;

	/** The amount of time before the LAN query is considered done */
	float LanQueryTimeLeft;

	FPVROSession() :
		LanAnnouncePort(PIXOVR_ANNOUNCE_PORT),
		LanGameUniqueId(PIXOVR_UNIQUE_ID),
		LanPacketPlatformMask(PIXOVR_PLATFORMMASK),
		LanQueryTimeout(PIXOVR_QUERY_TIMEOUT),
		LanBeacon(NULL),
		LanBeaconState(ELanBeaconState::NotUsingLanBeacon),
		LanNonce(0),
		LanQueryTimeLeft(0.0f)
	{
		if (!GConfig->GetInt(TEXT("LANSession"), TEXT("LanAnnouncePort"), LanAnnouncePort, GEngineIni))
		{
			LanAnnouncePort = PIXOVR_ANNOUNCE_PORT;
		}
		if (!GConfig->GetInt(TEXT("LANSession"), TEXT("LanGameUniqueId"), LanGameUniqueId, GEngineIni))
		{
			LanGameUniqueId = PIXOVR_UNIQUE_ID;
		}
	}

	virtual ~FPVROSession()
	{
		StopLANSession();
	}

	/**
	 * Creates the LAN beacon for queries/advertising servers
	 *
	 * @param QueryDelegate delegate to fire when a client query is received
	 * @param Port if -1, use LanAnnouncePort, otherwise use this port
	 */
	bool Host(FOnValidQueryPacketDelegate& QueryDelegate, int32 Port = -1);

	/**
	 * Creates the LAN beacon for queries/advertising servers
	 *
	 * @param Packet packet to be search when broadcasting the search
	 * @param ResponseDelegate delegate to fire when a server response is received
	 * @param TimeoutDelegate delegate to fire if we exceed maximum search time
	 *
	 * @return true if search was started successfully, false otherwise
	 */
	bool Search(class FNboSerializeToBuffer& Packet, FOnValidResponsePacketDelegate& ResponseDelegate, FOnSearchingTimeoutDelegate& TimeoutDelegate);

	/**
	 * Stops the LAN beacon from accepting broadcasts
	 */
	void StopLANSession();

	void Tick(float DeltaTime);

	/** create packet of MAX size */
	void CreateHostResponsePacket(FNboSerializeToBuffer& Packet, uint64 ClientNonce);
	void CreateClientQueryPacket(FNboSerializeToBuffer& Packet, uint64 ClientNonce);

	/**
	 * Uses the cached broadcast address to send packet to a subnet
	 *
	 * @param Packet the packet to send
	 * @param Length the size of the packet to send
	 */
	bool BroadcastPacket(uint8* Packet, int32 Length);

	/**
	 * Uses the cached broadcast address to send packet to a subnet
	 *
	 * @param Packet the packet to send
	 * @param Length the size of the packet to send
	 */
	bool BroadcastPacketFromSocket(uint8* Packet, int32 Length);

	ELanBeaconState::Type GetBeaconState() const
	{
		return LanBeaconState;
	}

	DEFINE_ONLINE_DELEGATE_THREE_PARAM(OnValidQueryPacket, uint8*, int32, uint64);
	DEFINE_ONLINE_DELEGATE_TWO_PARAM(OnValidResponsePacket, uint8*, int32);
	DEFINE_ONLINE_DELEGATE(OnSearchingTimeout);
};
