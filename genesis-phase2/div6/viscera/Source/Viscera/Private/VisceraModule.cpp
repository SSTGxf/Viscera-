// UE module registration. Empty translation unit offline; under UBT this
// registers the Runtime module. Not engine-compiled in Phase II.
#include "../Public/VisceraModule.h"
#ifdef WITH_UNREAL
#include "Modules/ModuleManager.h"
void FVisceraModule::StartupModule() {}
void FVisceraModule::ShutdownModule() {}
IMPLEMENT_MODULE(FVisceraModule, Viscera)
#endif
