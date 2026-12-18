#include "types.h"

struct VEntry { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj { char pad0[4]; VEntry *vtbl; };

struct GameInputButtonObj {
    char pad0[0x10];
    char device[1];
};

static inline s32 vcall_58(VObj *o) {
    VEntry *e = &o->vtbl[11];
    return e->fn((char *)o + e->delta);
}

extern "C" s32 func_0055EFC8(void *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void mGameInputButton__op_elem(GameInputButtonObj *arg0, void *arg1, s32 arg2, char **arg3, VObj **arg4) {
    s32 buf0[4];
    s32 newVal;
    s32 oldVal;
    if ((s32)arg3 > 0) {
        adhoc__boxInt(buf0, func_0055EFC8(arg0->device, vcall_58(*arg4)));
        if (arg1 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *(s32 *)arg1;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *(s32 *)arg1 = newVal;
        }
        HInt__dtor(buf0, 0x2);
    }
}
