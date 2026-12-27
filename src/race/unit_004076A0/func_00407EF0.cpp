/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "race/concourse_lighting.h"
struct Obj { char p0[0x14]; float x,y,z; ConcourseLighting sub; float px,py,pz; };
extern "C" void func_00407EF0(Obj *o,CourseScene *scene) {
 LightProbe p;
 float *py=&o->py;
 float zero=0.0f;
 p.clear();
 if(func_00409B68(&o->sub,o->px,*py,o->pz,scene,&p)) {
  *py=p.height;o->x=p.plane[0];o->y=p.plane[1];o->z=p.plane[2];
 } else {
  *py=zero;o->x=zero;o->z=zero;o->y=1.0f;
 }
}
