// Viscera Phase II: snapshot delta + fixed-step accumulator (portable, no UE).
// Delta is the replication/save-sync unit the UE component/subsystem layers
// transport; it carries only changed regions plus abstract meters.
// Fictional gameplay state only. No medical claims.
#pragma once
#include "viscera_core.hpp"
#include <cstdint>
#include <string>
namespace viscera {
struct SnapshotDiff {
  static constexpr int kSchemaVersion = 1;
  uint32_t region_mask = 0;                 // bit i set => regions[i] changed
  std::array<RegionState, kRegionCount> regions{};
  double stress = 0.0;
  double fatigue = 0.0;
  uint64_t tick_count = 0;
  bool empty() const { return region_mask == 0; }
};
// Exact comparison (deterministic sim state); NaN in either state => all regions flagged.
SnapshotDiff make_diff(const CharacterState& base, const CharacterState& next);
// Applies diff onto a copy of base. Returns false if diff values are invalid.
bool apply_diff(const CharacterState& base, const SnapshotDiff& diff, CharacterState& out, std::string& error);
// FNV-1a 64 over the deterministic serialization; sync/desync check, not security.
uint64_t state_checksum(const CharacterState& s);
std::string diff_to_json(const SnapshotDiff& d);

// Fixed-step accumulator so UE Tick (variable dt) drives the portable core
// deterministically; excess time is clamped to avoid spiral-of-death.
class TickAccumulator {
 public:
  explicit TickAccumulator(double step_seconds = 1.0 / 60.0, double max_frame_seconds = 0.25)
      : step_(step_seconds), max_frame_(max_frame_seconds) {}
  // Returns number of fixed steps to run for this frame; invalid dt => 0.
  int advance(double dt_seconds);
  double remainder() const { return acc_; }
  double step() const { return step_; }
 private:
  double step_, max_frame_, acc_ = 0.0;
};
} // namespace viscera
