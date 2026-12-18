#include "types.h"

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}
extern s32 D_006193D8;
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void func_0026DB68(s32 *arg0, s32 arg1, char **arg2) {
    s32 buf0[4];
    s32 newVal;
    s32 oldVal;
    s32 t1;
    if (arg1 == 0) {
        adhoc__boxInt(buf0, D_006193D8);
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(buf0, 0x2);
    } else {
        if (arg1 == 1) {
            t1 = vcall_58(*arg2);
            D_006193D8 = t1;
        }
    }
}
