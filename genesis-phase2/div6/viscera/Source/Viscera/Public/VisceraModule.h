// Viscera runtime module interface (UE layer, WITH_UNREAL only).
// Module graph: Viscera (Runtime, Default) <- VisceraEditor (Editor).
// Portable core (viscera_core/viscera_delta) has zero UE includes and is
// the unit-tested layer; this header is source architecture until a
// UE 5.9 SDK build proves it. No engine-compiled claim in Phase II.
#pragma once
#ifdef WITH_UNREAL
#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"
class FVisceraModule : public IModuleInterface {
 public:
  void StartupModule() override;
  void ShutdownModule() override;
};
#endif
