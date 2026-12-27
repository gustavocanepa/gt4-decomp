/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "course_scene.h"
struct Vec {float x,y,z; float &X(){return x;} float &Y(){return y;} float &Z(){return z;} };
struct Obj {char pad[0x100]; char matrix[0x40]; int frame; char p144[0x3c]; void *rng; CourseScene *scene; char controllers[0x14c]; float roll; Vec from, to, aimFrom, aimTo; float duration, timeout; unsigned long flags;};
struct Entry {char pad[0x18]; void *car;};
struct Context {char pad[0x10]; Entry *entry;};
extern "C" {
float func_00344798(void*,float); float func_00344828(void*,float);
float func_0036EA50(void*); float func_0036EA98(void*);
void func_0036F710(void*,float,float,float,float); float func_0036F778(void*,float);
void func_00384928(void*,void*,float,float); float func_00384A20(void*);
void func_00384E58(void*,void*,float,float,float); void func_00384EE8(void*,void*,int,float,float);
void func_003FCE70(void*); void func_003FCEA8(void*,void*,void*,float);
int func_003FE7B0(CourseScene*,void*,void*,void*,int*,float);
void func_004A0690(); void func_004A06F0(); void func_004A53F8(); void func_004A5400(); void func_004A7454(); void func_004A7550(void*);
void func_004A7844(float,float,float); void func_004A7988(float); void func_004A79B0(float); void func_004A79D8(float);
void func_005F5040(void*,void*); void func_005F5230(void*,void*); void func_005F5268(void*,void*);
}
static inline void copy(Vec *out,Vec *in){func_005F5040(&in->X(),&out->X());}
static inline void scale(Vec *p,float t){p->X()*=t;p->Y()*=t;p->Z()*=t;}
extern "C" int func_003837C0(Obj *self,int unused1,int unused2,Context *ctx){

 Vec delta; Vec angles; Vec hit,aim,pos,look; char curve[32]; Vec worldPos,start; int id;
 Entry *entry=ctx->entry; void *rng=self->rng;
 if(!entry)return 0;
 {
  void *car=entry->car; Vec *pp=&pos; Vec *pl=&look; Vec *pa=&aim; Vec *ph=&hit;
  self->timeout=0; *(int*)&self->flags=0;
  float one=1.0f;
  func_0036F710(curve,0x1.9999980000000p-4f,0x1.3333320000000p-2f,one,0x1.47ae140000000p-7f);
  float t=((float)self->frame/60.0f)/self->duration;
  if(t<=0.0f)t=0.0f; if(t>=one)t=one;
  t=func_0036F778(curve,t);
  Vec *base=&self->from;copy(pp,&self->to); func_005F5268(pp,base); scale(pp,t);func_005F5230(pp,base);
  Vec *target=&self->aimFrom;
  copy(pl,&self->aimTo);func_005F5268(pl,target);scale(pl,t);func_005F5230(pl,target);
  Vec *wp=&worldPos; Vec *st=&start;
  func_003FCE70(curve);*(int*)curve=2;copy(pa,pl);func_003FCEA8(curve,pa,car,0.0f);
  func_003FCE70(curve);*(int*)curve=2;copy(wp,pp);func_003FCEA8(curve,wp,car,0.0f);
  float x=func_00344798(car,0.0f);float y=worldPos.y;float z=func_00344828(car,0.0f);
  st->X()=x;start.y=y;start.z=z;
  id=*(int*)((char*)car+0x5ac);
  int collision=func_003FE7B0(self->scene,st,wp,ph,&id,0x1.3333320000000p-3f);
  if(collision)self->timeout=0x1.6666660000000p+0f;
  self->flags=(self->flags&0xffffff00ffffffffUL)|((unsigned long)(collision&255)<<32);
  copy(&delta,pa);func_005F5268(&delta,ph);
  angles.x=func_0036EA50(&delta); float pv=func_0036EA98(&delta); float *pitch=&angles.y; float *roll=&angles.z; *pitch=pv; *roll=self->roll;
  float *controller;
  if(*((unsigned char*)&self->flags+5)){
   controller=(float*)((char*)self+0x1a8);func_00384E58(controller,rng,*pitch,*pitch,0x1.9999980000000p-3f);
  }else{controller=(float*)((char*)self+0x1a8);func_00384EE8(controller,rng,0,*pitch,0x1.9999980000000p-3f);}
  *pitch=*controller;
  controller=(float*)((char*)self+0x198);target=(Vec*)((char*)self+0x188);
  t=-1.0f;one=1.0f;func_00384928(target,rng,one,t);func_00384928(controller,rng,one,t);
  func_004A0690();func_004A53F8();func_004A7454();
  t=0x1.6666660000000p-1f;func_004A79B0(func_00384A20(controller)*t);func_004A7988(func_00384A20(target)*t);
  func_004A79D8(*roll);func_004A7988(angles.x);func_004A79B0(*pitch);func_004A7844(-hit.x,-hit.y,-hit.z);
  func_004A7550(self->matrix);func_004A5400();func_004A06F0();
  self->flags&=0xffff00ffffffffffUL; 
 }
 return 1;
}
