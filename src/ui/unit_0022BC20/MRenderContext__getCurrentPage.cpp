#include "types.h"

extern "C" void mRenderContext__initHandleFromCast(s32 *arg0);
extern "C" s32 ui__readWordAt0x0Via0x38(s32 arg0);
extern "C" void mRootWindowHandle__initRetained(s32 *arg0, s32 *arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void mRootWindowHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mRenderContextHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MRenderContext__getCurrentPage(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 temp;
    s32 *ptemp = &temp;
    s32 newVal;
    s32 oldVal;

    mRenderContext__initHandleFromCast(p1);
    temp = ui__readWordAt0x0Via0x38(*p1);
    mRootWindowHandle__initRetained(buf0, ptemp);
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
    mRootWindowHandle__destroy(buf0, 2);
    mRenderContextHandle__destroy(p1, 2);
}
