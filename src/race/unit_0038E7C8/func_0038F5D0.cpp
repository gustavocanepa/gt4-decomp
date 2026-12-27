/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Draws the selected point lights of a car model, up to six (func_0038E7F8 lists them): pushes render state,
 * sets the projection (+-0.9, +-1), then transforms each light's position with func_004A7AA8, normalises it and
 * stores typeSize/|position| in w. The second loop hands each result, the light's colour and its size to
 * func_0038F408. Finally restores the state. Names are inferred. */
#include "race/light_selection.h"
struct Vec { float x,y,z,w; };
struct VE { short delta; short pad; void (*fn)(void *,float); };
struct Light { VE *vt; };
extern "C" void func_00105670(void *);
extern "C" void func_001056A0(void *);
extern "C" void func_0038F408(void *,void *,float) throw();
extern "C" void func_0049BBB0(int,int,int,int,int);
extern "C" void func_0049BBF0() throw();
extern "C" void func_0049FE28();
extern "C" void func_004A1638(int);
extern "C" void func_004A2808(int,float);
extern "C" void func_004A2980(int);
extern "C" void func_004A3998(int,float);
extern "C" void func_004A4910();
extern "C" void RaceEntryCar__update(int);
extern "C" void func_004A53F8();
extern "C" void func_004A5400();
extern "C" void pglPushAttrib(int);
extern "C" void func_004A5688();
extern "C" void func_004A5A90(float,float,float,float,float,float);
extern "C" void func_004A7454();
extern "C" void func_004A7890(float,float,float);
extern "C" void func_004A7AA8(void *,void *);
extern "C" void func_004AB040(int);
extern "C" void func_0038F5D0(ModelLights *self,Mat *mat,void *buffer,Light *light,s32 focus) {
    Vec transformed[6];
    int entryIndex=0;
    pglPushAttrib(0x8c7);
    RaceEntryCar__update(1); func_004A53F8(); func_004A7454();
    func_004A5A90(-0.9f,0.9f,-0.9f,0.9f,-1.0f,1.0f);
    RaceEntryCar__update(0); func_004A53F8(); func_004A7454();
    func_004A7890(-1.0f,1.0f,-1.0f);
    VE *e=light->vt+3;
    e->fn((char *)light+e->delta,0.0f);
    func_00105670(buffer); func_001056A0(mat);
    func_004A3998(4,1.0f);func_0049FE28();func_004A2980(0xffffff);
    func_004AB040(5);func_004AB040(4);func_004AB040(8);func_004AB040(2);
    func_004A1638(6);func_004A2808(0x44,0.0f);func_004AB040(15);func_004A1638(17);
    if(entryIndex<self->pointCount) {
    float *fieldG=&self->points[0].typeSize;
    Vec *sourceVec=(Vec *)&self->points[0].position;
    Vec *destVec=transformed;
    for (;entryIndex<self->pointCount;entryIndex++,fieldG=(float *)((char *)fieldG+40),sourceVec=(Vec *)((char *)sourceVec+40),destVec++) {
        func_004A7AA8(destVec,sourceVec);
        float x=destVec->x,y=destVec->y,z=destVec->z;
        float lengthSq=x*x+y*y+z*z;
        float fieldG2=*fieldG;
        float invLength;
        __asm__("rsqrt.s %0, %1, %2" : "=f"(invLength) : "f"(1.0f),"f"(lengthSq));
        destVec->x=x*invLength;destVec->y=y*invLength;destVec->z=z*invLength;
        destVec->w=fieldG2*invLength;
    }
    }
    entryIndex=0;
    func_004A7454();func_0049BBB0(4,0x32,0x31,0x27,0x32);
    if(entryIndex<self->pointCount) {
    float *fieldG=&self->points[0].size;Vec *sourceVec=(Vec *)&self->points[0].color;Vec *destVec=transformed;
    for(;entryIndex<self->pointCount;entryIndex++,destVec++,sourceVec=(Vec *)((char *)sourceVec+40),fieldG=(float *)((char *)fieldG+40))
        func_0038F408(destVec,sourceVec,*fieldG);
    }
    func_0049BBF0();func_004A2980(-1);func_004AB040(6);func_004A1638(15);
    RaceEntryCar__update(1);func_004A5400();RaceEntryCar__update(0);func_004A5400();
    func_004A5688();func_0049FE28();func_004A4910();
}
