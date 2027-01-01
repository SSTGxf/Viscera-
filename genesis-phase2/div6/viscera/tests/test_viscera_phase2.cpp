#include "../Source/Viscera/Public/viscera_delta.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
int main() {
  using namespace viscera;
  CharacterState a; a.id = "synthetic-1";
  CharacterState b = a;
  assert(b.apply_impact(Region::LeftLeg, 0.5));
  b.stress = 0.25; b.tick_count = 42;
  SnapshotDiff d = make_diff(a, b);
  assert(d.region_mask == (1u << (int)Region::LeftLeg));
  assert(!d.empty());
  CharacterState c; std::string e;
  assert(apply_diff(a, d, c, e));
  assert(c.serialize() == b.serialize());
  assert(state_checksum(c) == state_checksum(b));
  assert(state_checksum(a) != state_checksum(b));
  assert(make_diff(b, b).empty());
  SnapshotDiff bad = d; bad.region_mask = 1u << 20;
  assert(!apply_diff(a, bad, c, e));
  SnapshotDiff nan = d; nan.stress = std::nan("");
  assert(!apply_diff(a, nan, c, e));
  assert(diff_to_json(d).find("left_leg") != std::string::npos ||
         diff_to_json(d).find("LeftLeg") != std::string::npos ||
         diff_to_json(d).find("region_mask") != std::string::npos);
  TickAccumulator acc(1.0 / 60.0, 0.25);
  assert(acc.advance(0.0) == 0);
  assert(acc.advance(-1.0) == 0);
  assert(acc.advance(std::nan("")) == 0);
  assert(acc.advance(1.0 / 60.0) == 1);
  assert(acc.advance(1.0 / 30.0) == 2);
  TickAccumulator clamp_acc(1.0 / 60.0, 0.25);
  assert(clamp_acc.advance(10.0) == 15);  // clamped to 0.25s, no spiral
  std::cout << "viscera phase2: ALL PASS\n";
  return 0;
}
