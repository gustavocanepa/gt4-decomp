#include "types.h"

extern "C" void mSelectBox__initHandleFromCast(s32 *arg0);
extern "C" void hFunctionObject__initHandleFromCast(s32 *arg0, s32 arg1);
extern "C" void func_002DC178(s32 arg0, s32 *arg1);
extern "C" void hFunctionObjectHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mSelectBoxHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MSelectBox__makeDisableList(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 > 0) {
        s32 buf0[4];
        s32 buf1[4];

        mSelectBox__initHandleFromCast(buf0);
        hFunctionObject__initHandleFromCast(buf1, arg3);
        func_002DC178(buf0[0], buf1);
        hFunctionObjectHandle__destroy(buf1, 2);
        mSelectBoxHandle__destroy(buf0, 2);
    }
}
