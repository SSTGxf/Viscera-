// GameInstance subsystem: registry of live Viscera components, save/load
// fan-out, checksum audit. UE layer (WITH_UNREAL) only; source
// architecture in Phase II, not engine-compiled (no UE 5.9 SDK here).
#pragma once
#ifdef WITH_UNREAL
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VisceraSubsystem.generated.h"
class UVisceraComponent;
UCLASS()
class UVisceraSubsystem : public UGameInstanceSubsystem {
  GENERATED_BODY()
 public:
  void Register(UVisceraComponent* Component);
  void Unregister(UVisceraComponent* Component);
  // Deterministic JSON array of every registered state (save payload).
  FString SerializeAll() const;
  int32 RegisteredCount() const { return Components.Num(); }
 private:
  TArray<TWeakObjectPtr<UVisceraComponent>> Components;
};
#endif
