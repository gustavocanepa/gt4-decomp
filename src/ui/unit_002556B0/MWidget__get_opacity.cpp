#include "types.h"

struct RefCounter;

struct Obj {
    char pad0[4];
    char *vtbl;
};

struct VEntry_60 {
    s16 delta;
    s16 index;
    f32 (*fn)(void *);
};

static inline f32 vcall_60(Obj *o) {
    VEntry_60 *e = (VEntry_60 *)(o->vtbl + 0x60);
    return e->fn((char *)o + e->delta);
}

extern "C" void mWidget__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mWidgetHandle__destroy(void *arg0, int arg1);
extern "C" f32 ui__readFloatAt0x88(Obj *arg0);
extern "C" void mWidget__setOpacity(Obj *arg0, f32 fparg0);
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxFloat(void *arg0, float fparg0);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void MWidget__get_opacity(s32 *arg0, void *arg1, s32 arg2, Obj **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    f32 t1;
    s32 newVal;
    s32 oldVal;
    mWidget__initHandleFromCast(buf0, arg1);
    if (arg2 == 0) {
        t1 = ui__readFloatAt0x88((Obj *)buf0[0]);
        p_s2 = buf1;
        adhoc__boxFloat(p_s2, t1);
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain((RefCounter *)newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release((RefCounter *)oldVal);
            }
            *arg0 = newVal;
        }
        HFloat__dtor(p_s2, 0x2);
    } else if (arg2 == 1) {
        Obj *o = *arg3;
        Obj *s0 = (Obj *)buf0[0];
        mWidget__setOpacity(s0, vcall_60(o));
    }
    mWidgetHandle__destroy(buf0, 0x2);
}
