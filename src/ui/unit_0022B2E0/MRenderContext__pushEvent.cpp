#include "types.h"

extern "C" void mRenderContext__initHandleFromCast(s32 *arg0);
extern "C" void mEvent__initHandleFromCast(s32 *arg0, s32 arg1);
extern "C" void ui__forwardWordAt0x10_002319A0(s32 arg0, s32 *arg1);
extern "C" void mEventHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mRenderContextHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MRenderContext__pushEvent(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 == 1) {
        s32 buf0[4];
        s32 buf1[4];

        mRenderContext__initHandleFromCast(buf0);
        mEvent__initHandleFromCast(buf1, arg3);
        ui__forwardWordAt0x10_002319A0(buf0[0], buf1);
        mEventHandle__destroy(buf1, 2);
        mRenderContextHandle__destroy(buf0, 2);
    }
}
