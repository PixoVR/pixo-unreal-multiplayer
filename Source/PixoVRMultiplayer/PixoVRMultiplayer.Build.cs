// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

using System;
using System.IO;
using Microsoft.Extensions.Logging;

using UnrealBuildTool;

namespace UnrealBuildTool.Rules
{
	public class PixoVRMultiplayer : ModuleRules
	{
		public PixoVRMultiplayer(ReadOnlyTargetRules Target) : base(Target)
		{
			PublicDefinitions.Add("WITH_PIXOVR_LICENSING=0");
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

			//Logger.LogInformation(String.Format("Unreal version {0}.{1}.{2}", Target.Version.MajorVersion, Target.Version.MinorVersion, Target.Version.PatchVersion));

			PublicDependencyModuleNames.AddRange(
				new string[]
				{
					"Core",
                    "HTTP",
					"Json",
					"JsonUtilities",
					"OnlineSubsystemUtils",
					"Agones"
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
                PrivateDependencyModuleNames.AddRange(
                    new string[] {
                        "UnrealEd"
                    }
                );
            }

            if (Target.Version.MajorVersion >= 5)// && Target.Version.MinorVersion >= 2)
			{
				PublicDependencyModuleNames.AddRange(
					new string[]
					{
						"OnlineBase",
					}
				);
			}
		}
	}
}
