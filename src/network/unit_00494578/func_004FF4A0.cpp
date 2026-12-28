/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "sync_entry.h"
extern "C" int func_0052EEC8(SyncStartConfig *);
extern "C" int func_0052FA88();
extern "C" int func_0052FFB0(SyncStartConfig *, SyncStartResult *);
extern "C" int func_0053A860(void *);
extern "C" void func_0053A890(void *, unsigned int *);
extern "C" void func_00578B10(int);
extern "C" void *func_005A48D8(void *, int, unsigned int);
extern "C" int func_005A6AB0(void *, void *, int) throw();
extern "C" void func_004FF5B0(SyncCompletionEvent *);
union ResultWord { long bits; SyncStartResult result; };
struct Frame { int state[4]; SyncStartConfig req; char pad[8]; ResultWord out; char pad68[8]; char timer[16]; unsigned int elapsed; char pad84[12]; };
extern "C" int func_004FF4A0(char *self) {
 Frame sp;
 func_005A48D8(&sp.req,0,0x48);
 sp.out.bits=0;
 func_0052EEC8(&sp.req);
 sp.req.session=*(SyncSession **)(self+0x3f3c);
 sp.req.entryCount=0x21;
 sp.req.onComplete=func_004FF5B0;
 sp.req.mode=SYNC_MODE_0;
 func_005A6AB0(sp.req.text,self+0x222c,12);
 sp.state[1]=1;
 sp.req.completionContext=sp.state;
 sp.state[0]=0;
 sp.elapsed=0;
 func_0053A860(sp.timer);
 do {
  if(sp.state[1]) {
   if(func_0052FFB0(&sp.req,&sp.out.result)!=0) return 0;
   sp.state[1]=0;
  }
  func_0052FA88();
  func_0053A890(sp.timer,&sp.elapsed);
  func_00578B10(10000);
  if(sp.state[0]) break;
 } while(sp.elapsed<10000u);
 if(sp.state[0]) { *(int *)(self+0xfb8)=1; return 1; }
 return 0;
}
