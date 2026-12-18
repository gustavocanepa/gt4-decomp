#include "types.h"

extern "C" void mRenderContextHandle__destroy(void *arg0, int arg1);
extern "C" void mRenderContext__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_00231F60(s32 arg0, s32 arg1);
extern "C" void mWidgetHandle__destroy(void *arg0, int arg1);
extern "C" void mWidget__initHandleFromCast(void *arg0, void *arg1);

extern "C" void MRenderContext__set_popup_widget(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 s0 = arg3;

    if (arg2 == 1) {
        s32 buf0[4];
        s32 buf1[4];

        mRenderContext__initHandleFromCast(buf0, (void *)arg1);
        s32 *p1 = buf1;
        mWidget__initHandleFromCast(p1, (void *)s0);
        func_00231F60(buf0[0], p1[0]);
        mWidgetHandle__destroy(p1, 2);
        mRenderContextHandle__destroy(buf0, 2);
    }
}
