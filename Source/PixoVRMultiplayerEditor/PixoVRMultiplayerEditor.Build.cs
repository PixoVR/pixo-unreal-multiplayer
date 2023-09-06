using System.IO;
using System.Diagnostics;

namespace UnrealBuildTool.Rules
{
	public class PixoVRMultiplayerEditor : ModuleRules
	{
		public PixoVRMultiplayerEditor(ReadOnlyTargetRules Target) : base(Target)
		{
			PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

			var EngineDir = Path.GetFullPath(Target.RelativeEnginePath);

			PrivateDependencyModuleNames.AddRange(
				new string[]
				{
					"Core",
					"CoreUObject",
                    "PixoVRMultiplayer"
                }
			);

			if(Target.bBuildEditor == true)
			{
				PrivateDependencyModuleNames.AddRange(
					new string[] {
						"UnrealEd",
						"Settings"
					}
				);
			}
		}
	}
}
