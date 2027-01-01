// Editor module interface (WITH_EDITOR only under UBT). Phase II:
// source architecture, not engine-compiled, UE 5.9 SDK unavailable.
#pragma once
#ifdef WITH_UNREAL
#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"
class FVisceraEditorModule : public IModuleInterface {
 public:
  void StartupModule() override;   // register detail customization (TODO on UE machine)
  void ShutdownModule() override;
};
#endif
