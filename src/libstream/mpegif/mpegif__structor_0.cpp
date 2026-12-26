/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

struct Self { char p0[0x88]; int arg1,arg2; char p90[0x100]; int f190; char p194[0x238]; Thread *f3cc; int f3d0; void *f3d4,*f3d8,*f3dc; int f3e0,f3e4,f3e8,f3ec,f3f0,f3f4,f3f8,f3fc,f400,f404; void *vt; };
extern "C" char mpegif__vtable[],D_006C8498[],D_006C84B0[];
extern "C" int D_0064C4A8,D_00654D8C,D_0064C4AC,D_0064C4B4,D_00654D88,D_0064C4B8,D_0064C4B0;
extern "C" void func_00574D78(void *);
extern "C" void *func_00578E28(void *);
extern "C" int func_005632B8(int,int);
extern "C" int func_005ADCA0(void *);
extern "C" void *func_005A48D8(void *,int,unsigned int);
extern "C" int func_0054F748();
extern "C" void func_00576788(void *);
extern "C" void func_005767C0(void *);
extern "C" void func_0057B348(void *,void *,int,int);
extern "C" void func_0054DB78(void *);
struct Guard { void *lock; Guard(void *p) : lock(p) { func_00576788(lock); } ~Guard() { func_005767C0(lock); } };
extern "C" void mpegif__structor_0(Self *s,int arg1,int arg2) {
 void *base=(char *)s+0x380;
 s->vt=mpegif__vtable;
 func_00574D78((char *)s+0x2c0);
 func_00574D78((char *)s+0x2f0);
 func_00574D78((char *)s+0x320);
 func_00574D78((char *)s+0x350);
 func_00578E28(base);
 if(!D_0064C4A8) func_005632B8(arg1,arg2);
 char *name=D_006C8498;
 int *g1=&D_00654D8C;
 *g1=func_005ADCA0(name);
 int *g2=&D_0064C4AC;
 long invalid=-1;
 *g2=func_005ADCA0(D_006C84B0);
 D_0064C4B4=invalid;
 D_0064C4B0=0;
 D_0064C4B8=0;
 D_00654D88=0;
 s->arg1=arg1;
 s->arg2=arg2;
 s->f3f8=func_00578B50(0,0);
 s->f3f4=func_00578B50(3,0);
 s->f3f0=func_00578B50(2,1);
 s->f3ec=func_00578B50(2,2);
 s->f3cc=0;
 s->f3d0=0;
 s->f3e0=0;
 s->f400=func_005ADCA0(name);
 s->f3fc=invalid;
 s->f404=0;
 func_005A48D8((char *)s+0x198,0,0x94);
 func_005A48D8((char *)s+0x22c,0,0x94);
 func_005A48D8(s,0,0x80);
 func_005A48D8((char *)s+0x90,0,0x80);
 func_005A48D8((char *)s+0x110,0,0x80);
 s->f190=0;
 s->f3e8=func_0054F748();
 s->f3d4=func_00578CF0(0x10,0x2000);
 s->f3d8=func_00578CF0(0x10,0x2000);
 void *mem=func_00578CF0(0x80,0x28080);
 s->f3dc=mem;
 { Guard guard((char *)s+0x39c);
 func_0057B348(base,mem,0xa000,4); }
 s->f3e4=1;
 Thread *t=func_00578968(ThreadDescriptor(func_0054DB78,s),StackDescriptor(s->f3d4,0x2000).encoded(),
  func_00578610(func_00578B50(2,1)));
 s->f3cc=t;
 func_005788B8(t);
}
