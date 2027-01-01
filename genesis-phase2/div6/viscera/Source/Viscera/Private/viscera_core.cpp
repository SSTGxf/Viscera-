#include "../Public/viscera_core.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace viscera {
double clamp01(double v){ if(std::isnan(v)) return 0; return std::max(0.0,std::min(1.0,v)); }
static bool finite01(double v){ return std::isfinite(v)&&v>=0&&v<=1; }
const char* region_name(Region r){
  switch(r){case Region::Head:return "head";case Region::Torso:return "torso";
  case Region::LeftArm:return "left_arm";case Region::RightArm:return "right_arm";
  case Region::LeftLeg:return "left_leg";case Region::RightLeg:return "right_leg";
  default:return "unknown";}
}
bool region_from_name(const std::string& s, Region& out){
  for(int i=0;i<kRegionCount;i++){ Region r=static_cast<Region>(i); if(s==region_name(r)){out=r;return true;} }
  return false;
}
static void recompute(RegionState& s){ s.integrity=clamp01(s.integrity); s.impairment=clamp01(1.0-s.integrity); }
bool CharacterState::apply_impact(Region r,double sev){
  int i=static_cast<int>(r); if(i<0||i>=kRegionCount||!finite01(sev)) return false;
  regions[i].integrity-=sev; recompute(regions[i]);
  stress=clamp01(stress+sev*0.35); return true;
}
bool CharacterState::apply_recovery(Region r,double amt){
  int i=static_cast<int>(r); if(i<0||i>=kRegionCount||!finite01(amt)) return false;
  regions[i].integrity+=amt; recompute(regions[i]); return true;
}
bool CharacterState::tick(double dt,double exertion){
  if(!std::isfinite(dt)||dt<0||dt>3600||!finite01(exertion)) return false;
  fatigue=clamp01(fatigue + dt*(exertion*0.02 - (exertion<0.2?0.01:0.0)));
  double avg_imp=0; for(auto&s:regions) avg_imp+=s.impairment; avg_imp/=kRegionCount;
  double target=clamp01(avg_imp*0.7+fatigue*0.3);
  double step=std::min(1.0,dt*0.1);
  stress=clamp01(stress+(target-stress)*step);
  tick_count++; return true;
}
double CharacterState::mobility_factor() const{
  double base=(regions[4].integrity+regions[5].integrity)/2*0.7+regions[1].integrity*0.3;
  return clamp01(base*(1.0-fatigue*0.5));
}
double CharacterState::manipulation_factor() const{
  double base=(regions[2].integrity+regions[3].integrity)/2*0.7+regions[0].integrity*0.3;
  return clamp01(base*(1.0-stress*0.4));
}
bool CharacterState::validate(std::string& e) const{
  if(id.empty()){e="empty id";return false;}
  if(!finite01(stress)||!finite01(fatigue)){e="stress/fatigue out of range";return false;}
  for(auto&s:regions) if(!finite01(s.integrity)||!finite01(s.impairment)){e="region out of range";return false;}
  return true;
}
std::string CharacterState::serialize() const{
  char buf[1024]; std::string out="{\"schema\":1,\"id\":\""+id+"\",\"stress\":";
  snprintf(buf,sizeof buf,"%.6f,\"fatigue\":%.6f,\"tick\":%llu,\"regions\":{",stress,fatigue,(unsigned long long)tick_count);
  out+=buf;
  for(int i=0;i<kRegionCount;i++){
    snprintf(buf,sizeof buf,"%s\"%s\":{\"integrity\":%.6f,\"impairment\":%.6f}",i?",":"",region_name(static_cast<Region>(i)),regions[i].integrity,regions[i].impairment);
    out+=buf;
  }
  out+="}}"; return out;
}
// Minimal field extractor for our own deterministic format (not a general JSON parser).
static bool num_after(const std::string& j,const std::string& key,double& v){
  size_t p=j.find(key); if(p==std::string::npos) return false;
  p=j.find(':',p); if(p==std::string::npos) return false;
  try{ v=std::stod(j.substr(p+1)); }catch(...){ return false; } return std::isfinite(v);
}
bool CharacterState::deserialize(const std::string& j,std::string& e){
  double schema; if(!num_after(j,"\"schema\"",schema)||(int)schema!=kSchemaVersion){e="unsupported schema";return false;}
  CharacterState tmp;
  size_t ip=j.find("\"id\":\""); if(ip==std::string::npos){e="missing id";return false;}
  ip+=6; size_t ie=j.find('"',ip); if(ie==std::string::npos){e="bad id";return false;}
  tmp.id=j.substr(ip,ie-ip);
  if(!num_after(j,"\"stress\"",tmp.stress)||!num_after(j,"\"fatigue\"",tmp.fatigue)){e="missing meters";return false;}
  double t; if(num_after(j,"\"tick\"",t)&&t>=0) tmp.tick_count=(uint64_t)t;
  for(int i=0;i<kRegionCount;i++){
    std::string key="\""+std::string(region_name(static_cast<Region>(i)))+"\"";
    size_t p=j.find(key); if(p==std::string::npos){e="missing region "+key;return false;}
    std::string sub=j.substr(p);
    if(!num_after(sub,"\"integrity\"",tmp.regions[i].integrity)){e="missing integrity";return false;}
    recompute(tmp.regions[i]); // impairment derived, stored value not trusted
  }
  if(!tmp.validate(e)) return false;
  *this=tmp; return true;
}
} // namespace viscera
