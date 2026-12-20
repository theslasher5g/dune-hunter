using UnrealBuildTool;

public class DuneHunterEditorTarget : TargetRules
{
    public DuneHunterEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("DuneHunter");
    }
}
