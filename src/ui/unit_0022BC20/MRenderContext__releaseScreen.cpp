#include "types.h"

struct VEntry { s16 delta; s16 index; void (*fn)(void *); };
struct VObj { s32 m0; VEntry *vtbl; };
struct Guard { VObj *p; s32 pad[3]; };
extern "C" void mRenderContext__initHandleFromCast(Guard *);
extern "C" void mRenderContextHandle__destroy(Guard *, s32);

extern "C" void MRenderContext__releaseScreen(void) {
    Guard g;
    mRenderContext__initHandleFromCast(&g);
    {
        VObj *o = g.p;
        VEntry *e = &o->vtbl[70];
        e->fn((char *)o + e->delta);
    }
    mRenderContextHandle__destroy(&g, 2);
}
