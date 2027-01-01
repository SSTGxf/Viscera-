using UnrealBuildTool;
public class Viscera : ModuleRules
{
    public Viscera(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
        // Portable core (viscera_core) has no UE dependency and is unit-tested offline.
    }
}
