using UnrealBuildTool;

public class PawsAndPlayEditorTarget : TargetRules
{
	public PawsAndPlayEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		ExtraModuleNames.Add("PawsAndPlay");

		// UE 5.4 headers use the Clang-only __has_feature, which MSVC 14.39+ rejects; Source/MsvcCompat.h stubs it.
		bOverrideBuildEnvironment = true;
		AdditionalCompilerArguments = "/FI\"" + System.IO.Path.Combine(Target.ProjectFile.Directory.FullName, "Source", "MsvcCompat.h") + "\"";
	}
}
