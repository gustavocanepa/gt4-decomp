#include "types.h"
struct VEntry_58 { short delta; short index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}
extern "C" void mWidget__initHandleFromCast(void *, void *);
extern "C" void mWidgetHandle__destroy(void *, s32);
extern "C" void func_00266278(void *, s32);

struct A {
    void *p;
    s32 pad[3];
};

extern "C" void MWidget__set_tooltip(void *arg0, void *arg1, s32 arg2, char **arg3) {
    A a;
    s32 v = vcall_58(*arg3) != 0;
    mWidget__initHandleFromCast(&a, arg1);
    func_00266278(a.p, v);
    mWidgetHandle__destroy(&a, 2);
}
