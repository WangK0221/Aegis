// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class AegisEditorTarget : TargetRules
{
	public AegisEditorTarget( TargetInfo Target) : base(Target)
	{
		DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        Type = TargetType.Editor;

		ExtraModuleNames.AddRange( new string[] { "StoneDefence" } );
	}
}

