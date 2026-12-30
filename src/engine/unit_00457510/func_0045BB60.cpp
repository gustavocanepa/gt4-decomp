/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "car_collision.h"
using CarCollision::Body;
using CarCollision::Group;
struct Car { char pad[0x54c]; float value; };
extern "C" {
Car *func_0045B8A8(Group *, int) throw();
int func_00343BF0(void *);
void func_0045C488(void *,float);
void func_0045C530(void *,int);
void func_0045C578(Body *);
void func_0045C5A8(void *);
void func_0045C648(void *);
void func_0045C668(void *,float);
void func_0045C9F8(void *);
void func_0045CA60(void *,float);
void func_0045CC60(void *,void *);
int func_0045D8E0(void *);
void func_0045DB78(void *,float);
void func_0045DF80(void *);
void func_0045E028(void *);
void func_0045E570(void *);
void func_0045ECB0(void *,int);
void func_0045F340(void *);
void func_0045FAD0(void *,int);
void func_0045BB60(Group *p) {
 float finalTime=1.0f;
 int i,j;
 for(i=0;i<p->count;i++) {
  func_0045C488(&p->bodies[i],func_0045B8A8(p,i)->value);
  func_0045C530(&p->bodies[i],func_00343BF0(func_0045B8A8(p,i))==0);
 }
 for(int pass=0;pass<2;pass++) {
  for(i=0;i<p->count;i++) for(j=0;j<p->count;j++) if(i!=j) func_0045FAD0(&p->bodies[i],j);
  for(i=0;i<p->count;i++) func_0045C578(&p->bodies[i]);
  for(i=0;i<p->count;i++) func_0045C5A8(&p->bodies[i]);
  int selected=-1; float time=2.0f;
  for(i=0;i<p->count;i++) {
   func_0045C648(&p->bodies[i]);
   if(func_0045D8E0(&p->bodies[i])) {
    float t=p->bodies[i].hitTime;
    if(t<time) {time=t;selected=i+0x200;}
   }
   for(j=0;j<p->count;j++) if(i!=j) func_0045ECB0(&p->bodies[i],j);
   if(p->bodies[i].carHit) {
    float t=p->bodies[i].hitTime;
    if(t<time) {time=t;selected=i;}
   }
  }
  for(i=0;i<p->count;i++) func_0045DB78(&p->bodies[i],time);
  if(selected<0) break;
  finalTime=time;
  for(i=0;i<p->count;i++) func_0045C668(&p->bodies[i],time);
  if(selected&0x200) {
   if(p->bodies[selected&~0x200].vertexHit) func_0045E028(&p->bodies[selected&~0x200]);
   else func_0045E570(&p->bodies[selected&~0x200]);
  } else func_0045F340(&p->bodies[selected]);
 }
 for(i=0;i<p->count;i++) {
  func_0045CA60(&p->bodies[i],finalTime);
  func_0045DF80(&p->bodies[i]);
  func_0045C9F8(&p->bodies[i]);
  func_0045CC60(&p->bodies[i],func_0045B8A8(p,i));
 }
}
}
