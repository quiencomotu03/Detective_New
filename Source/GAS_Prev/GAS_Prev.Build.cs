// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GAS_Prev : ModuleRules
{
	public GAS_Prev(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput","GameplayTags", "EnhancedInput" , "GameplayTasks", "GameplayAbilities","Json", "JsonUtilities", "Http","UMG" ,"AIModule", "AnimGraphRuntime" });
	}
}
