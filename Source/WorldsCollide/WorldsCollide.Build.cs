using System.IO;
using UnrealBuildTool;

public class WorldsCollide : ModuleRules
{
	public WorldsCollide(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicIncludePaths.Add(ModuleDirectory);
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "UMG" });
		PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// The core is built by build.py and loaded at runtime; only its header is used here.
		PublicIncludePaths.Add(Path.Combine(ModuleDirectory, "../WorldsCollideCore/include"));

		string Folder = Target.Platform == UnrealTargetPlatform.Win64 ? "Win64"
			: Target.Platform == UnrealTargetPlatform.Mac ? "Mac" : "Linux";
		string Extension = Folder == "Win64" ? "dll" : Folder == "Mac" ? "dylib" : "so";
		string Config = Target.Configuration == UnrealTargetConfiguration.Shipping ? "Release" : "Debug";
		string Library = $"Binaries/Core/{Folder}/WorldsCollide.Core.{Config}.{Extension}";

		// Ships the library with packaged games.
		if (File.Exists(Path.Combine(ModuleDirectory, "../..", Library)))
		{
			RuntimeDependencies.Add("$(ProjectDir)/" + Library);
		}
	}
}
