#include "types.h"
struct VEntry_60 { short delta; short index; float (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline float vcall_60(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}
extern "C" void mProgress__initHandleFromCast(void *, void *);
extern "C" void mProgressHandle__destroy(void *, s32);
extern "C" void func_002289F8(void *, float);

struct A {
    void *p;
    s32 pad[3];
};

extern "C" void MProgress__set_value(void *arg0, void *arg1, s32 arg2, char **arg3) {
    A a;
    float v = vcall_60(*arg3);
    mProgress__initHandleFromCast(&a, arg1);
    func_002289F8(a.p, v);
    mProgressHandle__destroy(&a, 2);
}
