#include "types.h"

struct VEntry58 {
    s16 delta;
    s16 index;
    s32 (*fn)(void *);
};

struct VObj {
    s32 pad0;
    VEntry58 *vtbl;
};

static inline s32 vcall58(VObj *o) {
    VEntry58 *e = &o->vtbl[11];
    return e->fn((char *)o + e->delta);
}

extern "C" s32 func_005797A8(s32, s32, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void RefHandle__initRetained_00309348(void *, s32 *);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MCalendar__dateToDay(s32 *ret, s32 argc, VObj **args) {
    s32 result[4];
    if (argc >= 3) {
        s32 day = func_005797A8(vcall58(args[0]), vcall58(args[1]), vcall58(args[2]));
        adhoc__boxInt(result, day);
        if (ret != result) {
            s32 newVal = result[0];
            if (newVal != 0)
                RefCounter__retain(newVal);
            s32 oldVal = *ret;
            if (oldVal != 0)
                RefCounter__release(oldVal);
            *ret = newVal;
        }
        HInt__dtor(result, 2);
    } else {
        s32 zero = 0;
        RefHandle__initRetained_00309348(result, &zero);
        if (ret != result) {
            s32 newVal = result[0];
            if (newVal != 0)
                RefCounter__retain(newVal);
            s32 oldVal = *ret;
            if (oldVal != 0)
                RefCounter__release(oldVal);
            *ret = newVal;
        }
        RefHandle__destroy_00309378(result, 2);
    }
}
