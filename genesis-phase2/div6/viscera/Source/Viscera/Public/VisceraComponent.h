// Actor component owning one CharacterState. UE layer (WITH_UNREAL);
// offline, FVisceraStubCharacter in VisceraBlueprintInterface.h mirrors
// the surface for synthetic tests. Replication design: server owns the
// core state, clients receive SnapshotDiff (viscera_delta) and verify
// state_checksum; full serialize() is the save-game payload.
// NOT engine-compiled in Phase II: UE 5.9 SDK unavailable here.
#pragma once
#include "viscera_core.hpp"
#include "viscera_delta.hpp"
#ifdef WITH_UNREAL
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VisceraTypes.h"
#include "VisceraComponent.generated.h"

UCLASS(ClassGroup = (Viscera), meta = (BlueprintSpawnableComponent))
class UVisceraComponent : public UActorComponent {
  GENERATED_BODY()
 public:
  UVisceraComponent();
  UFUNCTION(BlueprintCallable, Category = "Viscera")
  void ApplyImpact(EVisceraRegion Region, double Severity);
  UFUNCTION(BlueprintCallable, Category = "Viscera")
  void ApplyRecovery(EVisceraRegion Region, double Amount);
  UFUNCTION(BlueprintPure, Category = "Viscera")
  double GetMobilityFactor() const;
  UFUNCTION(BlueprintPure, Category = "Viscera")
  double GetManipulationFactor() const;
  UFUNCTION(BlueprintPure, Category = "Viscera")
  FVisceraSnapshot GetSnapshot() const;
  virtual void TickComponent(float DeltaTime, ELevelTick TickType,
                             FActorComponentTickFunction* ThisTickFunction) override;
 private:
  viscera::CharacterState State;
  viscera::TickAccumulator Accumulator;
  UPROPERTY(EditAnywhere, Category = "Viscera", meta = (ClampMin = "0", ClampMax = "1"))
  double Exertion = 0.0;
};
#endif
