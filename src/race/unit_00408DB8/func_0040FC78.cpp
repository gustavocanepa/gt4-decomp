/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"
static inline f32 maxf(f32 a, f32 b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 minf(f32 a, f32 b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 absf(f32 a) { f32 r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(a)); return r; }

static inline f32 atLeast(const f32 &v, f32 lim) { return maxf(v,lim); }
static inline f32 clampr(f32 v, const f32 &lo, const f32 &hi) { return minf(maxf(v, lo), hi); }
namespace {
struct Line {
    f32 a,b;
    Line() {}
    void set(f32 slope,f32 intercept) { a=slope; b=intercept; }
    f32 at(f32 x) const { return a*x+b; }
};
}
extern "C" f32 func_0040F5C0(s32,f32);
extern "C" f32 func_0040F718(f32,f32);
extern "C" f32 func_0040F7C8(f32);
extern "C" void func_0040FC78(s32 side, f32 unusedAngle, f32 delta, f32 rate, f32 angle,
    s32 freeFlag, f32 *base, f32 *target, f32 *blend, f32 *pos, f32 *unused6, f32 *weight,
    f32 *const dist, f32 *const limit, f32 *const a, f32 *const b,
    f32 *unusedC, f32 *unusedD, f32 *unusedE, f32 *unusedF,
    s32 *const state, s32 *const other)
{
    f32 angleAbs=absf(angle);
    f32 range[2];
    range[0]=side==0?-0x1.7e04840000000p+1f:-0x1.69e9540000000p+1f;
    range[1]=side==0?0x1.69e9540000000p+1f:0x1.7e04840000000p+1f;
    f32 m=angleAbs*0x1.9999980000000p-4f;
    f32 lo=range[0]+m;
    f32 hi=range[1]-m;
    if(*other!=2) { range[1]=hi; range[0]=lo; }
    range[0]=minf(range[0],-0x1.2d97c60000000p+1f);
    range[1]=atLeast(range[1],0x1.2d97c60000000p+1f);
    s32 again,done;
    do {
        again=0;
        switch(*state) {
        case 0: {
            *pos+=delta;
            if(freeFlag) {
                if(*pos<range[0]) { *pos=range[0]; *state=1; }
                else if(range[1]<*pos) { *pos=range[1]; *state=1; }
            }
            f32 t=*pos;
            *base=t; *target=t; *blend=0;
            break;
        }
        case 1: {
            s32 o=*other;
            if(o==2||o==3||o==5||o==6) *state=0;
            else {
                Line line;
                Line *lp;
                if(angleAbs<0x1.921fb40000000p+1f) {
                    f32 signValue=*base;
                    lp=&line;
                    lp->set(-0x1.c71c7e0000000p-4f,0x1.9b0f520000000p+0f);
                    f32 low=0x1.41b2f40000000p-2f, high=0x1.921fb40000000p+0f;
                    f32 r=clampr(lp->at(angleAbs),low,high);
                    if(signValue<0.0f) r=-r;
                    *target=r; *blend=0;
                } else {
                    lp=&line;
                    lp->set(0x1.11110e0000000p-4f,-0x1.acee9a0000000p-3f);
                    f32 low=0x1.41b2f40000000p-2f, high=0x1.197c960000000p+0f;
                    f32 r=clampr(lp->at(angleAbs),low,high);
                    if(!(*base<0.0f)) r=-r;
                    *target=r; *blend=0;
                }
                if((side==0&&*limit<*target)||(side==1&&*limit>*target)) *state=2;
                else *state=3;
                f32 d=absf(*target-*base);
                *dist=d;
                if(d<0x1.41b2f40000000p-2f) *state=0;
                *pos=*base;
            }
            again=1;
            break;
        }
        case 2: case 3: {
            f32 t=clampr(absf(*target-*pos)/ *dist,0.0f,1.0f);
            f32 w;
            if(*state==3) { *blend=1.0f-t; w=func_0040F7C8(t)*0x1.9999980000000p-4f; }
            else { *blend=0; w=func_0040F7C8(t); }
            *weight=w;
            done=0;
            if(*pos<*target) {
                *pos+=func_0040F718(t,angle)*rate;
                if(*target<*pos) done=1;
            } else {
                *pos-=func_0040F718(t,angle)*rate;
                if(*pos<*target) done=1;
            }
            if(*state==2) *base=*pos;
            if(done) {
                f32 v=*target; *base=v; *pos=v;
                *blend=0; *weight=0; *state=0; *other=4;
            }
            break;
        }
        case 4: {
            s32 o=*other;
            if(o==2||o==3||o==5||o==6) *state=0;
            else {
                f32 k=*b;
                f32 x=*limit*(1.0f-k)+*a*k;
                *blend=0;
                f32 t=func_0040F5C0(side,x);
                *target=t;
                if((side==0&&*limit<t)||(side==1&&t<*limit)) *state=5;
                else *state=6;
                f32 d=absf(*target-*base);
                *dist=d;
                if(d<0x1.41b2f40000000p-2f) *state=0;
                *pos=*base;
            }
            again=1;
            break;
        }
        case 5: case 6: {
            f32 t=clampr(absf(*target-*pos)/ *dist,0.0f,1.0f);
            if(*state==6) { *blend=1.0f-t; *weight=0; }
            else { *blend=0; *weight=func_0040F7C8(t); }
            done=0;
            if(*pos<*target) {
                *pos+=func_0040F718(t,angle)*rate;
                if(*target<*pos) done=1;
            } else {
                *pos-=func_0040F718(t,angle)*rate;
                if(*pos<*target) done=1;
            }
            if(*state==5) *base=*pos;
            if(done) {
                f32 v=*target; *base=v; *pos=v;
                *blend=0; *weight=0; *state=0;
            }
            break;
        }
        case 7: {
            *state=8;
            *target=side==0?-0x1.197c960000000p+0f:0x1.197c960000000p+0f;
            f32 d=absf(*target-*base);
            *dist=d;
            if(d<0x1.41b2f40000000p-3f) *state=0;
            *pos=*base; again=1;
            break;
        }
        case 8: {
            if(*other==2) { *state=0; *other=4; }
            else {
                done=0;
                f32 t=clampr(absf(*target-*pos)/ *dist,0.0f,1.0f);
                *weight=func_0040F7C8(t);
                if(*pos<*target) {
                    *pos+=func_0040F718(t,angle)*rate;
                    if(*target<*pos) done=1;
                } else {
                    *pos-=func_0040F718(t,angle)*rate;
                    if(*pos<*target) done=1;
                }
                *base=*pos;
                if(done) {
                    f32 v=*target; *base=v; *pos=v;
                    *blend=0; *weight=0; *pos=*target; *state=0;
                }
            }
            break;
        }
        }
    } while(again);
}
