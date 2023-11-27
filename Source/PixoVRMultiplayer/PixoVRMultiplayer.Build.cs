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
					"PixoConfig",
					"PixoAuth"
				}
			);

			PrivateDependencyModuleNames.AddRange(
				new string[] {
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

			if (Target.Version.MajorVersion >= 5)
			{
				PublicDependencyModuleNames.Add("OnlineBase");

				//if (Target.Version.MinorVersion >= 2)
				//{
				//}
			}
		}
	}
}
