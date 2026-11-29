#include "android_performance_policy.h"
#include <cassert>
#include <cmath>
#include <iostream>
using namespace gta4::android_performance;
int main(){
  assert(LowerScale(0.35)==0.35);
  assert(LowerScale(0.5)==0.5);
  assert(std::abs(LowerScale(1.0)-0.7)<1e-8);
  assert(LowerScale(0.6)==0.5);
  assert(OwnsScale(0.700001,0.7));
  assert(!OwnsScale(0.85,0.7));
  assert(NeedsSession(true,false,false,true));
  assert(NeedsSession(true,true,true,true));
  assert(!NeedsSession(true,true,false,true));
  assert(!NeedsSession(false,false,true,true));
  assert(!NeedsSession(true,false,true,false));
  CompletionGaps g;
  g.Observe(1,33333);g.Observe(1,51000);g.Observe(1,150000);
  g.Observe(3,30000);g.Observe(1,3000000);g.Observe(0,999999);
  assert(g.samples==3 && g.over50==2 && g.over100==1);
  assert(g.maximum_us==150000 && g.coalesced==2);
  std::cout<<"Android performance policy regression tests passed\n";
}
