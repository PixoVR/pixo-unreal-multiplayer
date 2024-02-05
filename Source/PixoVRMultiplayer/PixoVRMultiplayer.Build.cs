// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

using System;
using System.IO;
using UnrealBuildTool;

namespace UnrealBuildTool.Rules
{
	public class PixoVRMultiplayer : ModuleRules
	{
		public PixoVRMultiplayer(ReadOnlyTargetRules Target) : base(Target)
		{
			PrivateDefinitions.Add("PIXOVRMULTIPLAYER_PACKAGE=1");
			PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

			PrivateIncludePaths.AddRange(
				new string[] {
					"PixoVRMultiplayer/Private"
				}
			);

			PublicIncludePaths.AddRange(
				new string[] {
					Path.Combine(ModuleDirectory,"Private"),
					ModuleDirectory
				}
			);

			PublicDependencyModuleNames.AddRange(
				new string[]
				{
					"Core",
					"HTTP",
					"Json",
					"JsonUtilities",
					"OnlineSubsystemUtils",
					"Agones",
					"ApexSDK"
					// ... add other public dependencies that you statically link with here ...
				}
			);

			PrivateDependencyModuleNames.AddRange(
				new string[] {
					"Core",
					"CoreUObject",
					"Engine",
					"Sockets",
					"Networking",
					"OnlineSubsystem",
					"Json",
					"WebSockets"
				}
			);

			if (Target.bBuildEditor == true)
			{
				PrivateDependencyModuleNames.Add("UnrealEd");
			}

			if (Target.Version.MajorVersion >= 5)// && Target.Version.MinorVersion >= 2)
			{
				PublicDependencyModuleNames.Add("OnlineBase");
			}

			if (Target.Platform == UnrealTargetPlatform.Android)
			{
				PublicDependencyModuleNames.Add("Launch");
				string PluginPath = Utils.MakePathRelativeTo(ModuleDirectory, Target.RelativeEnginePath);
				AdditionalPropertiesForReceipt.Add(
					"AndroidPlugin",
					Path.Combine(PluginPath, "Android_UPL.xml")
				);
			}
		}
	}
}
