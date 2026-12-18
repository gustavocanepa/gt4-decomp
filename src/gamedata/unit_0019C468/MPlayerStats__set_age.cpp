#include "types.h"

struct VEntry { s16 delta; s16 index; s32 (*fn)(void *); };
struct Obj { char pad0[4]; VEntry *vtbl; };

extern "C" void mPlayerStats__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mPlayerStatsHandle__destroy(void *arg0, int arg1);

extern "C" void MPlayerStats__set_age(void *a0, void *a1, void *a2, Obj **a3) {
    s32 buf[4];
    s32 s1;
    Obj *obj;
    VEntry *e;
    mPlayerStats__initHandleFromCast(buf, a1);
    s1 = buf[0];
    obj = *a3;
    e = &obj->vtbl[11];
    *(u8 *)((char *)s1 + 0x10) = e->fn((char *)obj + e->delta);
    mPlayerStatsHandle__destroy(buf, 2);
}
