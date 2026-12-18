#include "types.h"

struct VEntry_60 { s16 delta; s16 index; f32 (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline f32 vcall_60(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}

extern "C" void mWidget__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mWidgetHandle__destroy(void *arg0, int arg1);
extern "C" f32 ui__readFloatAt0x74(s32 arg0);
extern "C" void mWidget__setRotate(s32 arg0, f32 fparg0);
extern "C" void HFloat__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__boxFloat(void *arg0, f32 fparg0);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void MWidget__get_rotate(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 v_s0;
    s32 *p_s1;
    f32 t1;
    s32 newVal;
    s32 oldVal;
    mWidget__initHandleFromCast(buf0, arg1);
    if (arg2 == 0) {
        t1 = ui__readFloatAt0x74(buf0[0]);
        p_s1 = buf1;
        adhoc__boxFloat(p_s1, t1);
        if (arg0 != p_s1) {
            newVal = *p_s1;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HFloat__dtor(p_s1, 0x2);
    } else if (arg2 == 1) {
        v_s0 = buf0[0];
        t1 = vcall_60(*arg3);
        mWidget__setRotate(v_s0, t1);
    }
    mWidgetHandle__destroy(buf0, 0x2);
}
