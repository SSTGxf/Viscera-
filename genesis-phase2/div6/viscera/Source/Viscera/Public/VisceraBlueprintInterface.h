// Blueprint interface stub. Compiles as plain C++ offline; UE layer enabled only
// when built by UnrealBuildTool (WITH_UNREAL). UE physical build: PENDING/BLOCKED
// on this VM (no Unreal SDK present) - see div6/REPORT.md.
#pragma once
#include "viscera_core.hpp"
#ifdef WITH_UNREAL
#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "VisceraBlueprintInterface.generated.h"
UINTERFACE(Blueprintable)
class UVisceraCharacterState : public UInterface { GENERATED_BODY() };
class IVisceraCharacterState {
  GENERATED_BODY()
public:
  // UFUNCTION(BlueprintCallable, Category="Viscera") - enable after UHT pass on UE machine.
  virtual viscera::CharacterState GetVisceraState() const = 0;
  virtual void ApplyVisceraImpact(viscera::Region Region, double Severity) = 0;
  virtual double GetMobilityFactor() const = 0;
  virtual double GetManipulationFactor() const = 0;
};
#else
// Offline stub mirroring the Blueprint surface for synthetic tests.
class IVisceraCharacterState {
public:
  virtual ~IVisceraCharacterState() = default;
  virtual viscera::CharacterState GetVisceraState() const = 0;
  virtual void ApplyVisceraImpact(viscera::Region region, double severity) = 0;
  virtual double GetMobilityFactor() const = 0;
  virtual double GetManipulationFactor() const = 0;
};
class FVisceraStubCharacter : public IVisceraCharacterState {
  viscera::CharacterState state_;
public:
  viscera::CharacterState GetVisceraState() const override { return state_; }
  void ApplyVisceraImpact(viscera::Region r, double s) override { state_.apply_impact(r, s); }
  double GetMobilityFactor() const override { return state_.mobility_factor(); }
  double GetManipulationFactor() const override { return state_.manipulation_factor(); }
};
#endif
