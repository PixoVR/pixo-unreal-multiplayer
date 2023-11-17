\page match_making Matchmaking and Connecting Users

\section matchmakingandconnecting Matchmaking and Connecting Users

Setting up a server and matchmaking a user is quite simple.

## Setting Up Your Server

In order for your server to work with the PixoVR multiplayer platform and matchmaking system, you will
need to add a UMultiplayerManagerComponent to your project. UMultiplayerManagerComponent should be added to your game instance.

## Setting Up The Client

The Pixo Multiplayer Plugin requires [ApexSDK](https://docs.pixovr.com/ApexSDK-Unreal/)
Make sure the ApexSDK plugin is apart of your project.

## Connecting to the Server

The Pixo Unreal Multiplayer Plugin is just a customized OnlineSubsystem that can communicate with the PixoVR Multiplayer platform.
It is not advised that you make calls directly to the OnlineSubsystem. In order to connect, look towards the [UPixoMultiplayerFunctionLibrary](@ref UPixoMultiplayerFunctionLibrary),
which is a Blueprint Function Library. Callable in C++ and Blueprint.

[bool FindSessions(float InTimeoutInSeconds, bool bAutoJoinSession)](@ref UPixoMultiplayerFunctionLibrary::FindSessions): Used to find an on going session on a existing server or to establish a new server.
- `InTimeoutInSeconds` is the amount of time (in seconds) before [FindSessions](@ref UPixoMultiplayerFunctionLibrary::FindSessions) will timeout. Defaults to 120 seconds.
- `bAutoJoinSession` indicates whether the OnlineSubsystem will connect to the first session found, if any are found. If this is set to false, you will need to call [JoinFirstSession](@ref UPixoMultiplayerFunctionLibrary::JoinFirstSession). Defaults to true.

[bool JoinFirstSession()](@ref UPixoMultiplayerFunctionLibrary::JoinFirstSession): Used to connect to the first found server result.

Connecting to a server is quite fast when there is a free spot on an existing server. When a new server is being created, it can take over a minute.
The default timeout is 120 seconds, but can be increased. Anything less than this will be defaulted to 120 seconds.

## Online Session Events

If you need to know when a [FindSessions](@ref UPixoMultiplayerFunctionLibrary::FindSessions) has occured or a player is joining an online session, this section is for you. 
There are two components that are apart of the Pixo Multiplayer Plugin that expose this functionality to you.

### UOnlineSessionAwareActor

This Actor class exposes implementable events for you to implement, giving you information on when these events have occured.

[void OnFindSessionsStart()](@ref UOnlineSessionAwareActor::OnFindSessionsStart): This event occurs when FindSessions is called.

[void OnFindSessionsComplete(bool bWasSuccessful)](@ref UOnlineSessionAwareActor::OnFindSessionsComplete): This event occurs when FindSessions completes.
- `bWasSuccessful` indicates if any sessions were found.

[void OnCancelFindSessionsComplete(bool bWasSuccessful)](@ref UOnlineSessionAwareActor::OnCancelFindSessionsComplete): This event occurs when FindSessions is canceled.
- `bWasSuccessful` indicates if the session search was canceled successfully.

[void OnJoinSessionStart()](@ref UOnlineSessionAwareActor::OnJoinSessionStart): This event occurs when JoinSession is called.

[void OnJoinSessionComplete(FName SessionName, EJoinSessionCompleteResult Result)](@ref UOnlineSessionAwareActor::OnJoinSessionComplete): This event occurs when JoinSession is completed and a client has connected.
- `SessionName` is the name of the Unreal Online session that was joined.
- `Result` is the resulting information about the session joined.

[void OnStartSessionComplete(FName SessionName, bool bWasSuccessful)](@ref UOnlineSessionAwareActor::OnStartSessionComplete): This event occurs after a client has joined an online session.
- `SessionName` is the name of the Unreal Online session that was joined.
- `bWasSuccessful` indicates if the client was able to succcessfully start the session.

[void OnEndSessionComplete(FName SessionName, bool bWasSuccessful)](@ref UOnlineSessionAwareActor::OnEndSessionComplete): This event occurs when a client has ended their session.
- `SessionName` is the name of the Unreal Online session that was ended.
- `bWasSuccessful` indicates if the client was able to succcessfully end the session.

[void OnDestroySessionComplete(FName SessionName, bool bWasSuccessful)](@ref UOnlineSessionAwareActor::OnDestroySessionComplete): This event occurs when a client has destroyed the session they are apart of.
- `SessionName` is the name of the Unreal Online session that was destroyed.
- `bWasSuccessful` indicates if the client was able to succcessfully destroy the session.

### UOnlineSessionAwareComponent

This Component exposes bindable delegates, giving you information on when these events have occured.

[OnFindSessionsStart](@ref UOnlineSessionAwareComponent::OnFindSessionsStart): This event occurs when FindSessions is called.

[OnFindSessionsComplete(bool bWasSuccessful)](@ref UOnlineSessionAwareComponent::OnFindSessionsComplete): This event occurs when FindSessions completes.
- `bWasSuccessful` indicates if any sessions were found.

[OnCancelFindSessionsComplete(bool bWasSuccessful)](@ref UOnlineSessionAwareComponent::OnCancelFindSessionsComplete): This event occurs when FindSessions is canceled.
- `bWasSuccessful` indicates if the session search was canceled successfully.

[OnJoinSessionStart](@ref UOnlineSessionAwareComponent::OnJoinSessionStart): This event occurs when JoinSession is called.

[OnJoinSessionComplete(FName SessionName, EJoinSessionCompleteResult Result)](@ref UOnlineSessionAwareComponent::OnJoinSessionComplete): This event occurs when JoinSession is completed and a client has connected.
- `SessionName` is the name of the Unreal Online session that was joined.
- `Result` is the resulting information about the session joined.

[OnStartSessionComplete(FName SessionName, bool bWasSuccessful)](@ref UOnlineSessionAwareComponent::OnStartSessionComplete): This event occurs after a client has joined an online session.
- `SessionName` is the name of the Unreal Online session that was joined.
- `bWasSuccessful` indicates if the client was able to succcessfully start the session.

[OnEndSessionComplete(FName SessionName, bool bWasSuccessful)](@ref UOnlineSessionAwareComponent::OnEndSessionComplete): This event occurs when a client has ended their session.
- `SessionName` is the name of the Unreal Online session that was ended.
- `bWasSuccessful` indicates if the client was able to succcessfully end the session.

[OnDestroySessionComplete(FName SessionName, bool bWasSuccessful)](@ref UOnlineSessionAwareComponent::OnDestroySessionComplete): This event occurs when a client has destroyed the session they are apart of.
- `SessionName` is the name of the Unreal Online session that was destroyed.
- `bWasSuccessful` indicates if the client was able to succcessfully destroy the session.

## Notes when transitioning from any version prior to 1.2.0

If you're transitioning from a version of the Pixo Unreal Multiplayer plugin prior to 1.2.0, there are some changes you'll want to make note of or change.

Previously, the Pixo Unreal Multiplayer plugin had nothing else included in the plugin and you were required to add the `Agones` plugin to your project.
The `Agones` plugin codebase has been added to the Pixo Unreal Multiplayer plugin, no longer requring you to include it separately. If you currently have it in your `Plugins` folder, please remove it.
`ApexSDK` is also now required for the Pixo Unreal Multiplayer plugin to work. The benefit is that you, as the developer, no longer has to manage information going to the Pixo Unreal Multiplayer plugin.

With these changes, you'll want to repalce any calls in C++ to the original `FindSessions` call, either through the `OnlineSession` or the `UMultiplayerManagementComponent`, 
with the [FindSessions](@ref UPixoMultiplayerFunctionLibrary::FindSessions) found in [UPixoMultiplayerFunctionLibrary](@ref UPixoMultiplayerFunctionLibrary).

If you need to be notified when FindSession or JoinSession has started or completed, please use either the [UOnlineSessionAwareActor](@ref UOnlineSessionAwareActor) or
[UOnlineSessionAwareComponent](@ref UOnlineSessionAwareComponent).