// Copyright CIPHER. Editor build target.
using UnrealBuildTool;
using System.Collections.Generic;

public class CIPHEREditorTarget : TargetRules
{
	public CIPHEREditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("CIPHER");
	}
}
