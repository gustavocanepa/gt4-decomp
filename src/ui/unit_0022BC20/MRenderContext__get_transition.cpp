#include "types.h"

extern "C" void mRenderContextHandle__destroy(void *arg0, s32 arg1);
extern "C" void mRenderContext__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 ui__readWordAt0x6D8_00231098(s32 arg0);
extern "C" void func_002310F0(void *arg0, s32 arg1);
extern "C" void mTransitionHandle__initRetained(void *arg0, void *arg1);
extern "C" void mTransitionHandle__destroy(void *arg0, s32 arg1);
extern "C" void mTransition__initHandleFromCast(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MRenderContext__get_transition(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 *p1;
    s32 *p2;
    s32 *p3;
    s32 newVal;
    s32 oldVal;
    s32 t1;
    if (arg2 == 0) {
        mRenderContext__initHandleFromCast(buf0, arg1);
        p3 = buf3;
        t1 = ui__readWordAt0x6D8_00231098(buf0[0]);
        p1 = buf1;
        buf3[0] = t1;
        mTransitionHandle__initRetained(p1, p3);
        if (arg0 != p1) {
            newVal = p1[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        mTransitionHandle__destroy(p1, 2);
        mRenderContextHandle__destroy(buf0, 2);
    } else {
        if (arg2 > 0) {
            mRenderContext__initHandleFromCast(buf0, arg1);
            p2 = buf2;
            mTransition__initHandleFromCast(p2, arg3);
            func_002310F0((void *)buf0[0], p2[0]);
            mTransitionHandle__destroy(p2, 2);
            mRenderContextHandle__destroy(buf0, 2);
        }
    }
}
