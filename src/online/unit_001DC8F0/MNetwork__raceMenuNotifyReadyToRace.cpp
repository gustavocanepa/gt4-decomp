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

struct S00293B10;

extern "C" void mNetworkHandle__destroy(void *arg0, int arg1);
extern "C" void mNetwork__initHandleFromCast(void *arg0, void *arg1);
extern "C" void online__pass56AsArg1(struct S00293B10 *arg0, s32 arg1);

struct A {
    void *p;
    s32 pad[3];
};

extern "C" void MNetwork__raceMenuNotifyReadyToRace(void *arg0, void *arg1, s32 arg2, void **arg3) {
    A a;
    if (arg2 > 0) {
        s32 v = vcall_58((char *)*arg3) != 0;
        mNetwork__initHandleFromCast(&a, arg1);
        online__pass56AsArg1((S00293B10 *)a.p, v);
        mNetworkHandle__destroy(&a, 2);
    }
}
