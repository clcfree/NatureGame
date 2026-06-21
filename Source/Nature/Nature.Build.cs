// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Nature : ModuleRules
{
	public Nature(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", 
			"CoreOnline",
			"CoreUObject", 
			"ApplicationCore",
			"Engine",
			"PhysicsCore",
			"Slate", 
			"SlateCore", 
			"InputCore", 
			"AIModule",
			"UMG",
			"EnhancedInput",
			"GameplayTags",
			"GameplayTasks",
			"GameplayAbilities",
			"CommonUI",
			"GameSettings",
			"CommonGame",
			"CommonUser",
			"CommonInput",
			"GameSubtitles",
			"GameFeatures",
			"DeveloperSettings",
			"ModularGameplay",
			"ModularGameplayActors",
			"DataRegistry",
			"ReplicationGraph",
			"SignificanceManager",
			"Hotfix",
			"CommonLoadingScreen",
			"Niagara",
			"AsyncMixin",
			"ControlFlows",
			"PropertyPath"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"ModularGameplayActors", 
			"GameplayTasks",
			"NavigationSystem",
			"CommonLoadingScreen",
			"UMG",
			"GameplayAbilities", 
			"GameplayTags",
			"CommonUI",
			"AIModule",
			"UMG",
			"GameSettings",
			"GameSubtitles",
			"CommonGame",
			"CommonUser",
			"CommonInput",
			"GameplayMessageRuntime", 
			"GameFeatures", 
			"UIExtension",
			"PropertyPath",
			"Hotfix",
			"NetCore",
			"RHI",
			"Projects",
			"Gauntlet",
			"AudioMixer",
			"NetworkReplayStreaming",
			"AudioModulation",
			"EngineSettings",
			"DTLSHandlerComponent",
			"Json",
			"PlatformDLC"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
