#include "types.h"

struct RefCounter;

struct VEntryF {
    s16 delta;
    s16 index;
    f32 (*fn)(void *);
};

struct VObjF {
    char pad0[4];
    char *vtbl;
};

static inline f32 vcallf(VObjF *o) {
    VEntryF *e = (VEntryF *)(o->vtbl + 0x60);
    return e->fn((char *)o + e->delta);
}

extern "C" void mRenderContextHandle__destroy(void *arg0, int arg1);
extern "C" void mRenderContext__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 func_00232120(s32 arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void MRenderContext__openOSKeyboard(s32 *arg0, void *arg1, s32 arg2, VObjF **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 v_s0;
    f32 f22;
    f32 f21;
    f32 f20;
    s32 *p_s1;
    s32 r;
    s32 newVal;
    s32 oldVal;
    if (arg2 == 4) {
        mRenderContext__initHandleFromCast(buf0, arg1);
        v_s0 = buf0[0];
        f22 = vcallf(arg3[0]);
        f21 = vcallf(arg3[1]);
        f20 = vcallf(arg3[2]);
        r = func_00232120(v_s0, f22, f21, f20, vcallf(arg3[3]));
        p_s1 = buf1;
        adhoc__boxInt(p_s1, (void *)(s32)(r != 0));
        if (arg0 != p_s1) {
            newVal = *p_s1;
            if (newVal != 0) {
                RefCounter__retain((RefCounter *)newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release((RefCounter *)oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s1, 0x2);
        mRenderContextHandle__destroy(buf0, 0x2);
    }
}
