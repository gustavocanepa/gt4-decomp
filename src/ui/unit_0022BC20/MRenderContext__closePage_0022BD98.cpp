#include "types.h"

extern "C" void mRenderContextHandle__destroy(void *arg0, int arg1);
extern "C" void mRenderContext__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mRenderContext__closePage(s32 arg0, s32 arg1);
extern "C" void mRootWindowHandle__destroy(void *arg0, int arg1);
extern "C" void mRootWindow__initHandleFromCast(void *arg0, void *arg1);

extern "C" void MRenderContext__closePage(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 s0 = arg3;

    if (arg2 == 1) {
        s32 buf0[4];
        s32 buf1[4];

        mRenderContext__initHandleFromCast(buf0, (void *)arg1);
        s32 *p1 = buf1;
        mRootWindow__initHandleFromCast(p1, (void *)s0);
        mRenderContext__closePage(buf0[0], p1[0]);
        mRootWindowHandle__destroy(p1, 2);
        mRenderContextHandle__destroy(buf0, 2);
    }
}
