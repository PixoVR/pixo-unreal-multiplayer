\page getting_started Getting Started

\section uepixovrmultiplayer Pixo Unreal Multiplayer Plugin

The Pixo Unreal Multiplayer Plugin is a plugin containing a online subsystem designed to work with PixoVR's multiplayer server.
It utilizes [Agones](https://agones.dev/site/) and [OpenMatch](https://open-match.dev/site/) to dynamically create servers on an 
as-needed basis and match users based on organization and module.

## Setup

Besides the [Pixo Unreal Multiplayer Plugin](https://github.com/PixoVR/pixo-unreal-multiplayer), you will also need to include the [Agones Unreal Plugin](https://github.com/PixoVR/agones-unreal). We're currently using Agones release 1.32.

For local testing, you will also need to download the appropriate version of the [Agones Sidecar](https://github.com/googleforgames/agones/releases/download/v1.32.0/agonessdk-server-1.32.0.zip) that isn't dependant on Kubernetes.

Once you've added `Agones` and the `Pixo Unreal Multiplayer Plugin` to your project, you can continue on to configuring your project.

### Important Note

The Pixo Unreal Multiplayer Plugin is a Online Subsystem. All other Online Subsystem plugins should be disabled.  This includes `Online Subsystem iOS`, `Online Subsystem Google`, and `Online Subsystem NULL`.

### Configuration

In order to make multiplayer and the plugin work, you need to add configuration values to your projects configuration files.

#### DefaultEngine.ini

\code{.ini}
[Voice]
bEnabled=true

[OnlineSubsystem]
bHasVoiceEnabled=true
DefaultPlatformService=PixoVR
ModuleRedirects=(PixoVR=PixoVRMultiplayer)

[/Script/OnlineSubsystemUtils.IpNetDriver]
MaxClientRate=25000
MaxInternetClientRate=25000

[/Script/Engine.Player]
ConfiguredInternetSpeed=30000
ConfiguredLanSpeed=35000
\endcode

#### DefaultGame.ini

\code{.ini}
[PixoVRMultiplayer]
ServerURI="wss://match.apex.stage.pixovr.com/matchmake"
\endcode

### Local Server Testing

For testing your game server, you will need to be able to run Golang programs. The installer can be found [here](https://go.dev/doc/install).
After you've installed that, refer to the \ref local_server_testing page.
