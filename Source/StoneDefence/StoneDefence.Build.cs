// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class StoneDefence : ModuleRules
{
	public StoneDefence(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PrivateIncludePaths.Add(ModuleDirectory);
        PublicDependencyModuleNames.AddRange(new string[] 
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore" ,
            "Slate",
            "SlateCore",
            "UMG",
            "SimpleScreenMove",
            "ApexDestruction",
            "CascadeRuntime",
            "SimpleScrrenLoading",
            "SimpleArchives",
            "SimpleGameSettings",
            "SimpleTutoria",
            "AIModule",
            "SimpleDrawText",
            "ImageWrapper",
            "SimplePopup",
            "Landscape"
        });

        if (Target.Type != TargetType.Server)
        {
            // Only stage the images used by AegisArt. Keep the rest of the source art out of builds.
            foreach (string Image in new string[] {
                "UI/Hall/T_HallBg", "UI/Hall/T_Btn_Nor", "UI/Hall/T_Btn_Hor", "UI/Hall/T_Btn_Press",
                "UI/Hall/T_Mark", "UI/Select/T_SelectBg", "UI/Select/T_Level_TestMap",
                "UI/Game/T_Victory", "UI/Game/T_Defeat", "UI/Game/T_MiniMapFrame", "UI/Game/T_Gold", "UI/Game/T_Ico_Kill",
                "UI/Game/T_InventorySlot", "UI/Game/T_SkillSlot", "UI/Game/T_SettingsBtn",
                "UI/Game/T_Ico_Death", "UI/Game/T_Ico_Time", "UI/Game/T_HealthFill",
                "UI/Game/T_HealthFill_Enemy", "Skills/Player/T_Skill_Aegis",
                "UI/Game/T_Pip_Keep", "UI/Game/T_Pip_Tower", "UI/Game/T_Pip_Monster",
                "Towers/Alice/T_Icon", "Towers/Cannon/T_Icon", "Towers/Ball/T_Icon",
                "Skills/Character/T_Skill_Alice", "Skills/Character/T_Skill_Cannon",
                "Skills/Character/T_Skill_Ball", "Skills/Character/T_Skill_Scout"
            })
            {
                RuntimeDependencies.Add("$(ProjectDir)/Content/Aegis/" + Image + ".png", StagedFileType.UFS);
            }
        }

        if (Target.bBuildEditor == true)
        {
            PrivateDependencyModuleNames.AddRange(new string[] {
                "Persona"
            });
        }


        PrivateDependencyModuleNames.AddRange(new string[] { });

        // Uncomment if you are using Slate UI
        // PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
    }
}
