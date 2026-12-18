#include "types.h"
extern "C" void mRenderContextHandle__destroy(void *, s32) throw();
extern "C" s32 mRenderContext__initHandleFromCast(void *, s32) throw();
extern "C" float func_00251908(s32);
extern "C" void func_00251950(s32, float);
extern "C" void HFloat__dtor(void *, s32);
extern "C" void hFloat__initHandleFromCast(void *, s32);
extern "C" float adhoc__readFloatAt0x10(s32);
extern "C" void adhoc__boxFloat(void *, float);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MRenderContext__get_time_after_last_input(s32 *arg0, s32 arg1, s32 sel, s32 arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    if (sel == 0) {
        mRenderContext__initHandleFromCast(buf0, arg1);
        float f = func_00251908(*(s32 *)(buf0[0] + 0x10));
        s32 *p1 = buf1;
        adhoc__boxFloat(p1, f);
        if (arg0 != p1) {
            s32 newVal = *p1;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            s32 oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HFloat__dtor(p1, 2);
        mRenderContextHandle__destroy(buf0, 2);
    } else if (sel > 0) {
        hFloat__initHandleFromCast(buf0, arg3);
        s32 *p2 = buf2;
        mRenderContext__initHandleFromCast(p2, arg1);
        s32 h = *(s32 *)(p2[0] + 0x10);
        func_00251950(h, adhoc__readFloatAt0x10(buf0[0]));
        mRenderContextHandle__destroy(p2, 2);
        HFloat__dtor(buf0, 2);
    }
}
