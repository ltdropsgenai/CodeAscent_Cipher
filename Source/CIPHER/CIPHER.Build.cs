// Copyright CIPHER. Module build rules.
using UnrealBuildTool;

public class CIPHER : ModuleRules
{
	public CIPHER(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"UMG",          // in-world/HUD widgets (anagram lock, clue reader, HUD)
			"Slate",
			"SlateCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
