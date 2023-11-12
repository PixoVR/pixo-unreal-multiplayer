// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

#include "MultiplayerWebSocket.h"
#include "WebSocketsModule.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Async/Async.h"

DEFINE_LOG_CATEGORY_STATIC(LogMultiplayerWebSocket, Log, All);

#define Log(pmt, ...) UE_LOG(LogMultiplayerWebSocket, Log, TEXT(pmt), ##__VA_ARGS__)
#define Warn(pmt, ...) UE_LOG(LogMultiplayerWebSocket, Warning, TEXT(pmt), ##__VA_ARGS__)
#define Error(pmt, ...) UE_LOG(LogMultiplayerWebSocket, Error, TEXT(pmt), ##__VA_ARGS__)
#define Fatal(pmt, ...) UE_LOG(LogMultiplayerWebSocket, Fatal, TEXT(pmt), ##__VA_ARGS__)

MultiplayerWebSocket::MultiplayerWebSocket() :
	bShouldRestartOnBadClose(true),
	bShouldReplayLastRequestOnBadClose(true)
{

}

MultiplayerWebSocket::~MultiplayerWebSocket()
{
	Log("MultiplayerWebSocket destructor.");
	Disconnect();
}

void MultiplayerWebSocket::Disconnect()
{
	Log("MultiplayerWebSocket Disconnect.");
	if (WebSocket.IsValid() && WebSocket->IsConnected())
	{
		Log("Disconnecting...");
		// Clear the OnClosed event to prevent some access errors when the app is shutting down.
		WebSocket->OnClosed().Clear();
		WebSocket->OnConnected().Clear();
		WebSocket->OnConnectionError().Clear();
		WebSocket->Close();
	}

	WebSocket = nullptr;
}

bool MultiplayerWebSocket::AttemptConnect(const FString& Uri, const FString& Protocol, const FString& AuthenticationKey)
{
	Log("Connecting to websocket at %s", *Uri);
	
	if (AuthenticationKey.IsEmpty())
		return false;

	if (WebSocket.IsValid() && WebSocket->IsConnected())
		return false;

	SocketUri = Uri;

	if (Protocol.IsEmpty())
	{
		FString UrlPart;
		Uri.Split(TEXT("://"), &SocketProtocol, &UrlPart);
	}
	else
	{
		SocketProtocol = Protocol;
	}


	PendingWebsocketRequests.Empty();

	if (!WebSocket.IsValid() || CurrentKey != AuthenticationKey)
	{
		Log("Setting up the socket.");
		CurrentKey = AuthenticationKey;
		SetupSocket(WebSocket, Uri, Protocol, CurrentKey);
	}

	if (WebSocket)
	{
		Log("WebSocket connect called.");
		WebSocket->Connect();
	}
	else
	{
		return false;
	}

	return true;
}

bool MultiplayerWebSocket::IsWebsocketConnected()
{
	if (WebSocket.IsValid() && WebSocket->IsConnected())
		return true;

	return false;
}

void MultiplayerWebSocket::RequestMatchMake(int OrgId, int ModuleId, const FString& ServerVersion)
{
	FString JsonString = FString::Format(TEXT("{ \"moduleId\": {0}, \"serverVersion\": \"{1}\" }"), 
		{ FStringFormatArg(ModuleId), FStringFormatArg(ServerVersion) });

	Log("Sending %s for matchmaking.", *JsonString);
	PendingWebsocketRequests.Add(MultiplayerRequestData{ MultiplayerWebSocketRequestType::MatchMake, JsonString });

	if (WebSocket.IsValid() && WebSocket->IsConnected())
	{
		ProcessNextRequest();
	}
}

void MultiplayerWebSocket::SetupSocket(TSharedPtr<IWebSocket>& Socket, const FString& Uri, const FString& Protocol, const FString& AuthenticationKey)
{
	TMap<FString, FString> Headers;
	Headers.Add("Authorization", "Bearer: " + AuthenticationKey);

	Socket = FWebSocketsModule::Get().CreateWebSocket(Uri, Protocol, Headers);

	Socket->OnConnected().AddLambda([&]() -> void {
		Log("WebSocket connected.");
		AsyncTask(ENamedThreads::GameThread, [this] {
			ProcessNextRequest();
			SocketConnectedEvent.Broadcast();
		});
	});

	Socket->OnConnectionError().AddLambda([&](const FString& Error) -> void {
		Error("Failed to connect with error: %s", *Error);
		AsyncTask(ENamedThreads::GameThread, [this, Error] {
			CleanUpRequests();
			SocketConnectFailedEvent.Broadcast(Error);
		});
	});

	Socket->OnClosed().AddLambda([&, Uri, Protocol, AuthenticationKey](int32 StatusCode, const FString& Reason, bool bWasClean) -> void {
		Log("Socket closed with status %d, for reason %s", StatusCode, *Reason);
		AsyncTask(ENamedThreads::GameThread, [this, StatusCode, Reason, bWasClean, Uri, Protocol, AuthenticationKey] {
			CleanUpRequests();
			SocketDisconnectedEvent.Broadcast(StatusCode, Reason, bWasClean);
			// Bad close caused by underlying WebSocket implementation. Only happens in the editor.
			if (StatusCode == 1006 && bShouldRestartOnBadClose)
			{
				AttemptConnect(Uri, Protocol, AuthenticationKey);
				if (bShouldReplayLastRequestOnBadClose && LastWebSocketRequest.RequestType != MultiplayerWebSocketRequestType::Invalid)
				{
					PendingWebsocketRequests.Add(LastWebSocketRequest);
				}
			}
		});
	});

	Socket->OnMessage().AddLambda([&](const FString& Message) -> void {
		Log("Socket received message %s", *Message);
		AsyncTask(ENamedThreads::GameThread, [this, Message] {
			SocketMessageReceivedEvent.Broadcast(Message);
			LastWebSocketRequest.RequestType = MultiplayerWebSocketRequestType::Invalid;
			TSharedPtr<FJsonObject> JsonObject;
			if (DeserializeJson(Message, JsonObject))
			{
				auto ErrorField = JsonObject->TryGetField("error");
				if (ErrorField != nullptr)
				{
					if (ErrorField->AsBool())
					{
						Warn("Websocket received an error from the platform. Disconnecting websocket.");
						WebSocket->Close();
					}
				}
			}
		});
	});

	Socket->OnRawMessage().AddLambda([&](const void* Data, SIZE_T Size, SIZE_T BytesRemaining) -> void {
		// This code will run when we receive a raw (binary) message from the server.
		Log("A raw message was received of size %d.", Size);
	});

	Socket->OnMessageSent().AddLambda([&](const FString& MessageString) -> void {
		Log("Multiplayer message sent: %s", *MessageString);
		AsyncTask(ENamedThreads::GameThread, [this, MessageString] {
			ProcessNextRequest();
		});
	});
}

bool MultiplayerWebSocket::DeserializeJson(const FString& JsonString, TSharedPtr<FJsonObject>& OutJsonObject)
{
	OutJsonObject = MakeShareable(new FJsonObject);
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(*JsonString);

	return FJsonSerializer::Deserialize(Reader, OutJsonObject);
}

void MultiplayerWebSocket::ProcessNextRequest()
{
	if (PendingWebsocketRequests.Num() > 0)
	{
		auto NextRequest = PendingWebsocketRequests.Pop();

		switch (NextRequest.RequestType)
		{
		case MultiplayerWebSocketRequestType::MatchMake:
		{
			SendData(NextRequest.Json);
		}
		break;
		default:
			Error("Invalid request type submitted of type %d", NextRequest.RequestType);
		}

		LastWebSocketRequest = NextRequest;
	}
}

void MultiplayerWebSocket::CleanUpRequests()
{
	PendingWebsocketRequests.Empty();
}

void MultiplayerWebSocket::SendData(const FString& Data)
{
	AsyncTask(ENamedThreads::GameThread, [this, Data] {
		if (!WebSocket->IsConnected())
		{
			return;
		}

		WebSocket->Send(Data);
	});
}

#undef Fatal
#undef Error
#undef Warn
#undef Log