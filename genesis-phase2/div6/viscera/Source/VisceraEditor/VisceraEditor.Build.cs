using UnrealBuildTool;
// Editor-only module: detail customizations / debug viewer for Viscera
// state. Never linked into cooked builds (Type=Editor in .uplugin).
// Source architecture only in Phase II; no UE 5.9 SDK build was run.
public class VisceraEditor : ModuleRules
{
    public VisceraEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "Viscera" });
        PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore", "UnrealEd", "PropertyEditor" });
    }
}
