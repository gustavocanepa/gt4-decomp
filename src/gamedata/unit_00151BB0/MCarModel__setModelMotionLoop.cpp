#include "types.h"
struct VEntry_58 { short delta; short index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}
extern "C" void mCarModel__initHandleFromCast(void *, void *);
extern "C" void mCarModelHandle__destroy(void *, s32);
extern "C" void func_00153F28(void *, s32);

struct A {
    void *p;
    s32 pad[3];
};

extern "C" void MCarModel__setModelMotionLoop(void *arg0, void *arg1, s32 arg2, char **arg3) {
    A a;
    s32 v;
    if (arg2 > 0) {
        v = vcall_58(*arg3) != 0;
    } else {
        v = 1;
    }
    mCarModel__initHandleFromCast(&a, arg1);
    func_00153F28(a.p, v);
    mCarModelHandle__destroy(&a, 2);
}
