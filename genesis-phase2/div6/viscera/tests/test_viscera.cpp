#include "../Source/Viscera/Public/viscera_core.hpp"
#include "../Source/Viscera/Public/VisceraBlueprintInterface.h"
#include <cassert>
#include <cmath>
#include <iostream>
using namespace viscera;
int main(){
  CharacterState c; std::string e;
  assert(c.validate(e) && c.mobility_factor()==1.0);
  assert(c.apply_impact(Region::LeftLeg,0.6));
  assert(std::abs(c.regions[4].impairment-0.6)<1e-9 && c.mobility_factor()<0.8 && c.stress>0);
  assert(!c.apply_impact(Region::Head, NAN) && !c.apply_impact(Region::Head,1.5));
  assert(c.apply_recovery(Region::LeftLeg,0.6) && c.regions[4].integrity==1.0);
  for(int i=0;i<100;i++) assert(c.tick(1.0,1.0));
  assert(c.fatigue>0.9 && c.tick_count==100 && !c.tick(-1,0));
  std::string s=c.serialize(); CharacterState d;
  assert(d.deserialize(s,e) && d.id==c.id && std::abs(d.fatigue-c.fatigue)<1e-6);
  assert(!d.deserialize("{\"schema\":99}",e));
  assert(!d.deserialize("not json",e));
  FVisceraStubCharacter stub; stub.ApplyVisceraImpact(Region::RightArm,0.5);
  assert(stub.GetManipulationFactor()<1.0 && stub.GetVisceraState().regions[3].impairment==0.5);
  Region r; assert(region_from_name("torso",r)&&r==Region::Torso && !region_from_name("spleen",r));
  std::cout<<"viscera: ALL PASS (synthetic)\n"; return 0;
}
