#include "types.h"

struct VEntry {
    short delta;
    short index;
    s32 (*fn)(void *);
};

static inline s32 vcall_B0(char *o) {
    VEntry *e = (VEntry *)(*(char **)(o + 0x4C) + 0xB0);
    return e->fn(o + e->delta);
}

extern "C" void mMemoryCardFile__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mMemoryCardFileHandle__destroy(void *arg0, int arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" int __dynamic_cast_2(void *arg0, void *arg1, int arg2, void *arg3, void *arg4, void *arg5);
extern char D_005D15A8[];
extern char D_005D1260[];

extern "C" void MMemoryCardFile__get_racesubmode(void **arg0, void *arg1) {
    s32 buf0[4];
    s32 var;
    void *obj;
    s32 r;

    mMemoryCardFile__initHandleFromCast(buf0, arg1);
    obj = *(void **)((char *)buf0[0] + 0x10);
    var = 0;
    if (obj != 0) {
        char *desc = *(char **)((char *)obj + 0x4C);
        var = __dynamic_cast_2(*(void **)(desc + 4), D_005D15A8, 0,
                            (char *)obj + *(s16 *)desc, D_005D1260, obj);
    }
    mMemoryCardFileHandle__destroy(buf0, 2);
    if (var != 0) {
        r = vcall_B0((char *)var);
    } else {
        r = -1;
    }
    adhoc__boxInt(buf0, (void *)r);
    if ((void *)arg0 != (void *)buf0) {
        void *newVal = (void *)buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        void *oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(buf0, 2);
}
