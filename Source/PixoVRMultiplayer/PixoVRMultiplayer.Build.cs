// Copyright(c) 2023 PixoVR, LLC. All Rights Reserved.

using UnrealBuildTool;
using System.IO;
using System.Diagnostics;
using System;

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

		Console.WriteLine(String.Format("Unreal version {0}.{1}.{2}", Target.Version.MajorVersion, Target.Version.MinorVersion, Target.Version.PatchVersion));

        PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"HTTP",
				"Json",
				"JsonUtilities",
				"OnlineBase",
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

        if (Target.Version.MajorVersion >= 5 && Target.Version.MinorVersion >= 2)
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
