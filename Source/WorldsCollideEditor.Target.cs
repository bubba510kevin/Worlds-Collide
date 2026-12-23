using UnrealBuildTool;

public class WorldsCollideEditorTarget : TargetRules
{
	public WorldsCollideEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("WorldsCollide");
	}
}
