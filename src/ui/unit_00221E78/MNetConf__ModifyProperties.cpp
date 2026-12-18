#include "types.h"

struct VEntry { s16 delta; s16 index; void (*fn)(void *); };
struct VObj { s32 m0; VEntry *vtbl; };
struct Guard { VObj *p; s32 pad[3]; };
extern "C" void mNetConf__initHandleFromCast(Guard *);
extern "C" void mNetConfHandle__destroy(Guard *, s32);

extern "C" void MNetConf__ModifyProperties(void) {
    Guard g;
    mNetConf__initHandleFromCast(&g);
    {
        VObj *o = g.p;
        VEntry *e = &o->vtbl[100];
        e->fn((char *)o + e->delta);
    }
    mNetConfHandle__destroy(&g, 2);
}
