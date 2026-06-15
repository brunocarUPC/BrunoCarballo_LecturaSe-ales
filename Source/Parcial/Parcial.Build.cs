// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Parcial : ModuleRules
{
	public Parcial(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Parcial",
			"Parcial/Variant_Platforming",
			"Parcial/Variant_Platforming/Animation",
			"Parcial/Variant_Combat",
			"Parcial/Variant_Combat/AI",
			"Parcial/Variant_Combat/Animation",
			"Parcial/Variant_Combat/Gameplay",
			"Parcial/Variant_Combat/Interfaces",
			"Parcial/Variant_Combat/UI",
			"Parcial/Variant_SideScrolling",
			"Parcial/Variant_SideScrolling/AI",
			"Parcial/Variant_SideScrolling/Gameplay",
			"Parcial/Variant_SideScrolling/Interfaces",
			"Parcial/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
