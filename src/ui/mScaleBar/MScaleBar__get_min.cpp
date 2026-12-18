#include "types.h"

struct VEntry {
    short delta;
    short index;
    f32 (*fn)(void *);
};

struct VObj {
    char pad0[4];
    char *vtbl;
};

struct Obj {
    char pad0[4];
};

extern "C" void mScaleBarHandle__destroy(void *arg0, int arg1);
extern "C" void mScaleBar__initHandleFromCast(void *arg0, void *arg1);
extern "C" f32 ui__readFloatAt0xC8_00238F78(Obj *arg0);
extern "C" void ui__writeFloatPairAt0xD0And0xC8(Obj *arg0, f32 v);
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxFloat(void *arg0, float fparg0);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MScaleBar__get_min(s32 *arg0, void *arg1, s32 arg2, VObj **arg3) {
    Obj *h[4];
    if (arg2 == 0) {
        s32 buf[4];
        s32 *buf0;
        s32 newVal;
        s32 oldVal;
        f32 f;
        mScaleBar__initHandleFromCast(h, arg1);
        f = ui__readFloatAt0xC8_00238F78(h[0]);
        buf0 = buf;
        adhoc__boxFloat(buf0, f);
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
        HFloat__dtor(buf0, 2);
        mScaleBarHandle__destroy(h, 2);
    } else if (arg2 == 1) {
        mScaleBar__initHandleFromCast(h, arg1);
        {
            Obj *hv = h[0];
            VObj *o = *arg3;
            VEntry *e = (VEntry *)(o->vtbl + 0x60);
            ui__writeFloatPairAt0xD0And0xC8(hv, e->fn((char *)o + e->delta));
        }
        mScaleBarHandle__destroy(h, 2);
    }
}
