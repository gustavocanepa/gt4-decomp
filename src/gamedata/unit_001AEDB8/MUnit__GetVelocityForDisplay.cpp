#include "types.h"

extern "C" char PDISTD__UNIT_MANAGER[];

struct VEntry_60 { s16 delta; s16 index; f32 (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline f32 vcallf_60(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}

extern "C" f32 func_00472940(s32 *p, f32 x);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);
extern "C" void HInt__dtor(void *arg0, s32 arg1);

extern "C" void MUnit__GetVelocityForDisplay(s32 *arg0, s32 arg1, void **arg2) {
    s32 buf0[4];
    s32 newVal;
    s32 oldVal;
    if (arg1 > 0) {
        f32 r = vcallf_60((char *)(*(s32 *)arg2));
        if (*(s32 *)PDISTD__UNIT_MANAGER != 0) {
            r = func_00472940((s32 *)PDISTD__UNIT_MANAGER, r * 0x1.1C71C6p-2f);
        }
        s32 t = (s32)(r + 0x1.0p-1f);
        adhoc__boxInt(buf0, (void *)t);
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
    }
}
