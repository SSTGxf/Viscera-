// UE-facing reflected types. Only compiled by UnrealBuildTool/UHT when
// WITH_UNREAL is defined. Phase II status: source architecture only, the
// UE 5.9 SDK is NOT available in this environment, so no engine-compiled
// claim is made. Offline builds see the portable core types only.
#pragma once
#include "viscera_core.hpp"
#ifdef WITH_UNREAL
#include "CoreMinimal.h"
#include "VisceraTypes.generated.h"

UENUM(BlueprintType)
enum class EVisceraRegion : uint8 {
  Head UMETA(DisplayName = "Head"),
  Torso UMETA(DisplayName = "Torso"),
  LeftArm UMETA(DisplayName = "Left Arm"),
  RightArm UMETA(DisplayName = "Right Arm"),
  LeftLeg UMETA(DisplayName = "Left Leg"),
  RightLeg UMETA(DisplayName = "Right Leg")
};

USTRUCT(BlueprintType)
struct FVisceraRegionState {
  GENERATED_BODY()
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Viscera", meta = (ClampMin = "0", ClampMax = "1"))
  double Integrity = 1.0;
  UPROPERTY(BlueprintReadOnly, Category = "Viscera")
  double Impairment = 0.0;
};

USTRUCT(BlueprintType)
struct FVisceraSnapshot {
  GENERATED_BODY()
  UPROPERTY(BlueprintReadOnly, Category = "Viscera")
  TArray<FVisceraRegionState> Regions;
  UPROPERTY(BlueprintReadOnly, Category = "Viscera")
  double Stress = 0.0;
  UPROPERTY(BlueprintReadOnly, Category = "Viscera")
  double Fatigue = 0.0;
  UPROPERTY(BlueprintReadOnly, Category = "Viscera")
  double MobilityFactor = 1.0;
  UPROPERTY(BlueprintReadOnly, Category = "Viscera")
  double ManipulationFactor = 1.0;
};
#endif // WITH_UNREAL
