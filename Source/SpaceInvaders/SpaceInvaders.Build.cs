// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class SpaceInvaders : ModuleRules
{
	public SpaceInvaders(ReadOnlyTargetRules Target) : base(Target)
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
			"SpaceInvaders",
			"SpaceInvaders/Variant_Platforming",
			"SpaceInvaders/Variant_Platforming/Animation",
			"SpaceInvaders/Variant_Combat",
			"SpaceInvaders/Variant_Combat/AI",
			"SpaceInvaders/Variant_Combat/Animation",
			"SpaceInvaders/Variant_Combat/Gameplay",
			"SpaceInvaders/Variant_Combat/Interfaces",
			"SpaceInvaders/Variant_Combat/UI",
			"SpaceInvaders/Variant_SideScrolling",
			"SpaceInvaders/Variant_SideScrolling/AI",
			"SpaceInvaders/Variant_SideScrolling/Gameplay",
			"SpaceInvaders/Variant_SideScrolling/Interfaces",
			"SpaceInvaders/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
