#include "types.h"

struct VEntry { s16 delta; s16 index; s32 (*fn)(void *); };
struct Obj { s32 m0; VEntry *vtbl; };
struct Inner { char pad0[0x4A]; s16 f4A; };
struct Holder { char pad0[0x10]; Inner *in; };
struct Guard { Holder *p; s32 pad[3]; };

extern "C" void mMemoryCardFile__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mMemoryCardFileHandle__destroy(void *arg0, int arg1);

extern "C" void MMemoryCardFile__set_dispstep(void *a0, void *a1, void *a2, Obj **a3) {
    Guard g;
    mMemoryCardFile__initHandleFromCast(&g, a1);
    Obj *o = *a3;
    Inner *in = g.p->in;
    VEntry *e = &o->vtbl[11];
    in->f4A = e->fn((char *)o + e->delta);
    mMemoryCardFileHandle__destroy(&g, 2);
}
