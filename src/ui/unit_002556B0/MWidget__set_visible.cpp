#include "types.h"

struct VEntry_58 {
    short delta;
    short index;
    s32 (*fn)(void *);
};

struct VObj_58 {
    char pad0[4];
    VEntry_58 *vtbl;
};

static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}

struct S00265E50;

extern "C" void mWidgetHandle__destroy(void *arg0, int arg1);
extern "C" void mWidget__initHandleFromCast(void *arg0, void *arg1);
extern "C" void ui__setBit14At0x98(struct S00265E50 *arg0, s32 arg1);

struct A {
    void *p;
    s32 pad[3];
};

extern "C" void MWidget__set_visible(void *arg0, void *arg1, s32 arg2, void **arg3) {
    A a;
    s32 v = 1;
    if (arg2 != 0) {
        v = vcall_58((char *)*arg3) != 0;
    }
    mWidget__initHandleFromCast(&a, arg1);
    ui__setBit14At0x98((S00265E50 *)a.p, v);
    mWidgetHandle__destroy(&a, 2);
}
