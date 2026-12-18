#include "types.h"

extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" s32 func_0022F350(s32);
extern "C" void mRenderContextHandle__destroy(void *, s32);
extern "C" void mWidgetHandle__initRetained(void *, s32 *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mWidgetHandle__destroy(void *, s32);

extern "C" void MRenderContext__getPrelightWidget(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 v;
    s32 newVal;
    s32 oldVal;
    mRenderContext__initHandleFromCast(buf0, arg1);
    v = func_0022F350(buf0[0]);
    mRenderContextHandle__destroy(buf0, 0x2);
    if (v == 0)
        return;
    buf1[0] = v;
    mWidgetHandle__initRetained(buf0, buf1);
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
    mWidgetHandle__destroy(buf0, 0x2);
}
