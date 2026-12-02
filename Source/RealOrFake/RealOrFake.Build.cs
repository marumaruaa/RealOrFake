// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class RealOrFake : ModuleRules
{
	public RealOrFake(ReadOnlyTargetRules Target) : base(Target)
	{
		RuntimeDependencies.Add("$(ProjectDir)/Content/Investigation/*.json", StagedFileType.UFS);
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
            "NavigationSystem",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { "SlateCore", "MediaAssets", "AudioMixer", "Json", "JsonUtilities" });

		PublicIncludePaths.AddRange(new string[] {
			"RealOrFake",
			"RealOrFake/Variant_Horror",
			"RealOrFake/Variant_Horror/UI",
			"RealOrFake/Variant_Shooter",
			"RealOrFake/Variant_Shooter/AI",
			"RealOrFake/Variant_Shooter/UI",
			"RealOrFake/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
