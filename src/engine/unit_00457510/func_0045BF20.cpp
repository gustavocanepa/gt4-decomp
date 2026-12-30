/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "car_collision.h"
using CarCollision::Body;
using CarCollision::Group;
struct Cfg { char pad[0x54C]; float f54C; };
extern "C" Cfg *func_0045B8A8(Group *, int) throw();
extern "C" void func_0045C488(Body *, float);
extern "C" void func_0045C530(Body *, int);
extern "C" void func_0045C578(Body *);
extern "C" void func_0045C5A8(Body *);
extern "C" void func_0045C648(Body *);
extern "C" void func_0045C668(Body *, float);
extern "C" void func_0045C9F8(Body *);
extern "C" void func_0045CA60(Body *, float);
extern "C" void func_0045CC60(Body *, Cfg *);
extern "C" int func_0045D8E0(Body *);
extern "C" void func_0045DB78(Body *, float);
extern "C" void func_0045DF80(Body *);
extern "C" void func_0045E028(Body *);
extern "C" void func_0045E570(Body *);
extern "C" void func_0045BF20(Group *o, int i) {
 float f=1.0f;
 func_0045C488(&o->bodies[i],func_0045B8A8(o,i)->f54C);
 func_0045C530(&o->bodies[i],0);
 for(int n=0;n<2;n++) {
  func_0045C578(&o->bodies[i]);
  func_0045C5A8(&o->bodies[i]);
  func_0045C648(&o->bodies[i]);
  if(func_0045D8E0(&o->bodies[i])==0) {
   func_0045DB78(&o->bodies[i],2.0f); break;
  }
  f=o->bodies[i].hitTime;
  func_0045DB78(&o->bodies[i],f);
  func_0045C668(&o->bodies[i],f);
  if(o->bodies[i].vertexHit) func_0045E028(&o->bodies[i]);
  else func_0045E570(&o->bodies[i]);
 }
 func_0045CA60(&o->bodies[i],f);
 func_0045DF80(&o->bodies[i]);
 func_0045C9F8(&o->bodies[i]);
 func_0045CC60(&o->bodies[i],func_0045B8A8(o,i));
}
