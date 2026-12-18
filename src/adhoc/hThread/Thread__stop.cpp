#include "types.h"

struct Obj { char pad[0x34]; s32 m34; char pad2[8]; s32 m40; s32 m44; s32 m48; };
struct Guard { Obj *p; s32 pad[3]; };

extern "C" void *hThread__initHandleFromCast(Guard *);
extern "C" void hThreadHandle__destroy(Guard *, s32);

extern "C" void Thread__stop(void) {
    Guard g;
    Obj *p;
    hThread__initHandleFromCast(&g);
    p = g.p;
    p->m34 = 2;
    p->m48 = p->m40;
    hThreadHandle__destroy(&g, 2);
}
