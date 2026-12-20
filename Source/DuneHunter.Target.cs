using UnrealBuildTool;

public class DuneHunterTarget : TargetRules
{
    public DuneHunterTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("DuneHunter");
    }
}
