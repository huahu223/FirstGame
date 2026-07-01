// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class EndCpp : ModuleRules
{
	public EndCpp(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate",
			"Niagara",
			"PhysicsCore"
			
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"EndCpp",
			"EndCpp/Variant_Platforming",
			"EndCpp/Variant_Platforming/Animation",
			"EndCpp/Variant_Combat",
			"EndCpp/Variant_Combat/AI",
			"EndCpp/Variant_Combat/Animation",
			"EndCpp/Variant_Combat/Gameplay",
			"EndCpp/Variant_Combat/Interfaces",
			"EndCpp/Variant_Combat/UI",
			"EndCpp/Variant_SideScrolling",
			"EndCpp/Variant_SideScrolling/AI",
			"EndCpp/Variant_SideScrolling/Gameplay",
			"EndCpp/Variant_SideScrolling/Interfaces",
			"EndCpp/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
