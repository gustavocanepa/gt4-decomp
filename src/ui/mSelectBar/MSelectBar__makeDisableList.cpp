#include "types.h"

extern "C" void mSelectBar__initHandleFromCast(s32 *arg0);
extern "C" void hFunctionObject__initHandleFromCast(s32 *arg0, s32 arg1);
extern "C" void func_002D8100(s32 arg0, s32 *arg1);
extern "C" void hFunctionObjectHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mSelectBarHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MSelectBar__makeDisableList(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 > 0) {
        s32 buf0[4];
        s32 buf1[4];

        mSelectBar__initHandleFromCast(buf0);
        hFunctionObject__initHandleFromCast(buf1, arg3);
        func_002D8100(buf0[0], buf1);
        hFunctionObjectHandle__destroy(buf1, 2);
        mSelectBarHandle__destroy(buf0, 2);
    }
}
