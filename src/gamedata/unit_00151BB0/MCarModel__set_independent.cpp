#include "types.h"
struct VEntry_58 { short delta; short index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}
extern "C" void mCarModel__initHandleFromCast(void *, void *);
extern "C" void mCarModelHandle__destroy(void *, s32);
extern "C" void gamedata__writeWordAt0x90(void *, s32);

struct A {
    void *p;
    s32 pad[3];
};

extern "C" void MCarModel__set_independent(void *arg0, void *arg1, s32 arg2, char **arg3) {
    A a;
    s32 v = vcall_58(*arg3) != 0;
    mCarModel__initHandleFromCast(&a, arg1);
    gamedata__writeWordAt0x90(a.p, v);
    mCarModelHandle__destroy(&a, 2);
}
