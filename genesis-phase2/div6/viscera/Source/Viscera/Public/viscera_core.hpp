// Viscera portable core: fictional game character state.
// Abstract gameplay meters only. No medical claims, diagnosis, or treatment modeling.
#pragma once
#include <array>
#include <cstdint>
#include <string>
namespace viscera {
enum class Region : int { Head=0, Torso, LeftArm, RightArm, LeftLeg, RightLeg, Count };
constexpr int kRegionCount = static_cast<int>(Region::Count);
const char* region_name(Region r);
bool region_from_name(const std::string& s, Region& out);

struct RegionState {
  double integrity = 1.0;   // 0..1, 1 = unimpaired in fiction
  double impairment = 0.0;  // 0..1 derived gameplay penalty factor
};
struct CharacterState {
  static constexpr int kSchemaVersion = 1;
  std::string id = "synthetic-1";
  std::array<RegionState, kRegionCount> regions{};
  double stress = 0.0;    // 0..1 abstract meter
  double fatigue = 0.0;   // 0..1 abstract meter
  uint64_t tick_count = 0;

  bool apply_impact(Region r, double severity);       // severity 0..1; false on invalid/NaN
  bool apply_recovery(Region r, double amount);       // fictional in-game recovery only
  bool tick(double dt_seconds, double exertion);      // exertion 0..1; updates stress/fatigue
  double mobility_factor() const;      // legs+torso, scaled by fatigue, 0..1
  double manipulation_factor() const;  // arms+head, scaled by stress, 0..1
  bool validate(std::string& error) const;
  std::string serialize() const;                       // deterministic JSON, schema v1
  bool deserialize(const std::string& json, std::string& error); // strict-ish, version checked
};
double clamp01(double v);
} // namespace viscera
