using UnrealBuildTool;

public class DuneHunter : ModuleRules
{
    public DuneHunter(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] {
            "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "AIModule", "GameplayTasks",
            "PhysicsCore", "NavigationSystem"
        });
    }
}
