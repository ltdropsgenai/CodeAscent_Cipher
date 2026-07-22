// Copyright CIPHER. Runtime (game) build target.
using UnrealBuildTool;
using System.Collections.Generic;

public class CIPHERTarget : TargetRules
{
	public CIPHERTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("CIPHER");
	}
}
