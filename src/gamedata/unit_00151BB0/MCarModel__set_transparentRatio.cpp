#include "types.h"
struct VEntry_60 { short delta; short index; float (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline float vcall_60(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}
extern "C" void mCarModel__initHandleFromCast(void *, void *);
extern "C" void mCarModelHandle__destroy(void *, s32);
extern "C" void gamedata__writeFloatPairAt0x50And0x4C(void *, float);

struct A {
    void *p;
    s32 pad[3];
};

extern "C" void MCarModel__set_transparentRatio(void *arg0, void *arg1, s32 arg2, char **arg3) {
    A a;
    float v = vcall_60(*arg3);
    mCarModel__initHandleFromCast(&a, arg1);
    gamedata__writeFloatPairAt0x50And0x4C(a.p, v);
    mCarModelHandle__destroy(&a, 2);
}
