#include "../Public/viscera_delta.hpp"
#include <cmath>
#include <cstdio>
namespace viscera {
static bool same(double a, double b) { return a == b; }
SnapshotDiff make_diff(const CharacterState& base, const CharacterState& next) {
  SnapshotDiff d;
  for (int i = 0; i < kRegionCount; i++) {
    const auto& a = base.regions[i];
    const auto& b = next.regions[i];
    if (!same(a.integrity, b.integrity) || !same(a.impairment, b.impairment)) {
      d.region_mask |= (1u << i);
      d.regions[i] = b;
    }
  }
  d.stress = next.stress;
  d.fatigue = next.fatigue;
  d.tick_count = next.tick_count;
  return d;
}
bool apply_diff(const CharacterState& base, const SnapshotDiff& diff, CharacterState& out, std::string& error) {
  if (diff.region_mask >> kRegionCount) { error = "region_mask has bits outside region count"; return false; }
  out = base;
  for (int i = 0; i < kRegionCount; i++)
    if (diff.region_mask & (1u << i)) out.regions[i] = diff.regions[i];
  out.stress = diff.stress;
  out.fatigue = diff.fatigue;
  out.tick_count = diff.tick_count;
  return out.validate(error);
}
uint64_t state_checksum(const CharacterState& s) {
  const std::string j = s.serialize();
  uint64_t h = 1469598103934665603ull;
  for (unsigned char c : j) { h ^= c; h *= 1099511628211ull; }
  return h;
}
std::string diff_to_json(const SnapshotDiff& d) {
  char buf[1024];
  int n = snprintf(buf, sizeof buf,
      "{\"schema\":%d,\"region_mask\":%u,\"stress\":%.6f,\"fatigue\":%.6f,\"tick_count\":%llu,\"regions\":[",
      SnapshotDiff::kSchemaVersion, d.region_mask, d.stress, d.fatigue,
      (unsigned long long)d.tick_count);
  std::string o(buf, n > 0 ? (size_t)n : 0);
  bool first = true;
  for (int i = 0; i < kRegionCount; i++) {
    if (!(d.region_mask & (1u << i))) continue;
    char rb[192];
    snprintf(rb, sizeof rb, "%s{\"region\":\"%s\",\"integrity\":%.6f,\"impairment\":%.6f}",
             first ? "" : ",", region_name(static_cast<Region>(i)),
             d.regions[i].integrity, d.regions[i].impairment);
    o += rb;
    first = false;
  }
  return o + "]}";
}
int TickAccumulator::advance(double dt) {
  if (!std::isfinite(dt) || dt <= 0 || step_ <= 0) return 0;
  if (dt > max_frame_) dt = max_frame_;
  acc_ += dt;
  int steps = 0;
  while (acc_ >= step_) { acc_ -= step_; steps++; }
  return steps;
}
} // namespace viscera
