using UnrealBuildTool;

public class WorldsCollideTarget : TargetRules
{
	public WorldsCollideTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("WorldsCollide");
	}
}
