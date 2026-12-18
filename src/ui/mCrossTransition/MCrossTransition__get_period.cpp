#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" void mCrossTransition__initHandleFromCast(void *);
extern "C" void hFloat__initHandleFromCast(void *, void *);
extern "C" f32 adhoc__readFloatAt0x10(s32);
extern "C" void func_0028A968(s32, f32);
extern "C" void HFloat__dtor(void *, s32);
extern "C" void mCrossTransitionHandle__destroy(void *, s32);
extern "C" f32 func_0028A938(s32);
extern "C" void adhoc__boxFloat(void *, f32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MCrossTransition__get_period(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s1;
    s32 v_s0;
    s32 *p_s2;
    f32 t1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mCrossTransition__initHandleFromCast(buf0);
        p_s1 = buf1;
        hFloat__initHandleFromCast(p_s1, arg3);
        v_s0 = buf0[0];
        func_0028A968(v_s0, adhoc__readFloatAt0x10(*p_s1));
        HFloat__dtor(p_s1, 0x2);
        mCrossTransitionHandle__destroy(buf0, 0x2);
    } else {
        mCrossTransition__initHandleFromCast(buf0);
        t1 = func_0028A938(buf0[0]);
        p_s2 = buf2;
        adhoc__boxFloat(p_s2, t1);
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HFloat__dtor(p_s2, 0x2);
        mCrossTransitionHandle__destroy(buf0, 0x2);
    }
}
