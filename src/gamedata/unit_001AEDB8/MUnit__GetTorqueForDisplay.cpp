#include "types.h"

struct func_00472A08_p;

struct VEntry_60 { s16 delta; s16 index; f32 (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline f32 vcallf_60(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}

extern "C" char PDISTD__UNIT_MANAGER[];
extern "C" f32 func_00472A08(struct func_00472A08_p *p, f32 x);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);
extern "C" void HInt__dtor(void *arg0, s32 arg1);

extern "C" void MUnit__GetTorqueForDisplay(s32 *arg0, s32 arg1, void **arg2) {
    s32 buf0[4];
    s32 newVal;
    s32 oldVal;
    if (arg1 > 0) {
        adhoc__boxInt(buf0, (void *)(s32)(func_00472A08((struct func_00472A08_p *)PDISTD__UNIT_MANAGER, vcallf_60((char *)*arg2)) + 0.5f));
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
