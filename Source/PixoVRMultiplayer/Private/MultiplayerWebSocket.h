// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "IWebSocket.h"

enum MultiplayerWebSocketRequestType : uint8_t
{
    Invalid,
    MatchMake
};

struct MultiplayerRequestData
{
    uint8_t RequestType;
    FString Json;
};

class MultiplayerWebSocket
{
public:

    MultiplayerWebSocket();
    ~MultiplayerWebSocket();

    DECLARE_EVENT(MultiplayerWebSocket, FSocketConnected);
    FSocketConnected& OnWebSocketConnected() { return SocketConnectedEvent; }

    DECLARE_EVENT_OneParam(MultiplayerWebSocket, FSocketConnectFailed, const FString&);
    FSocketConnectFailed& OnWebSocketConnectFailed() { return SocketConnectFailedEvent; }

    DECLARE_EVENT_ThreeParams(MultiplayerWebSocket, FSocketDisconnected, int32 StatusCode, const FString& Reason, bool bWasClean);
    FSocketDisconnected& OnWebSocketDisconnected() { return SocketDisconnectedEvent; }

    DECLARE_EVENT_OneParam(MultiplayerWebSocket, FSocketMessageReceived, const FString&);
    FSocketMessageReceived& OnWebSocketMessageReceived() { return SocketMessageReceivedEvent; }

    bool AttemptConnect(const FString& Uri, const FString& Protocol = "wss", const FString& AuthenticationKey = "");
    void Disconnect();
    bool IsWebsocketConnected();
    void RequestMatchMake(int OrgId, int ModuleId, const FString& ServerVersion);

private:
    bool DeserializeJson(const FString& JsonString, TSharedPtr<FJsonObject>& OutJsonObject);
    void SetupSocket(TSharedPtr<IWebSocket>& Socket, const FString& Uri, const FString& Protocol, const FString& AuthenticationKey);
    void ProcessNextRequest();
    void CleanUpRequests();

    void SendData(const FString& Data);

public:
    // Bad Closes are when the underlying implementation of WebSockets cause new sockets
    // to close when a Read or Send occurs. The error code is 1006 and only happens in the editor.
    bool bShouldRestartOnBadClose;
    bool bShouldReplayLastRequestOnBadClose;

private:
    TSharedPtr<IWebSocket> WebSocket;
    TArray<MultiplayerRequestData> PendingWebsocketRequests;
    MultiplayerRequestData LastWebSocketRequest;

    FSocketConnected SocketConnectedEvent;
    FSocketConnectFailed SocketConnectFailedEvent;
    FSocketDisconnected SocketDisconnectedEvent;
    FSocketMessageReceived SocketMessageReceivedEvent;

    FString SocketUri;
    FString SocketProtocol;
    FString CurrentKey;
};