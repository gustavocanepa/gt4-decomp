#include "types.h"

extern "C" void mKeyboardBox__initHandleFromCast(s32 *arg0);
extern "C" void mInputTextFace__initHandleFromCast(s32 *arg0, s32 arg1);
extern "C" void func_002AC440(s32 arg0, s32 *arg1);
extern "C" void mInputTextFaceHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mKeyboardBoxHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MKeyboardBox__bind(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 > 0) {
        s32 buf0[4];
        s32 buf1[4];

        mKeyboardBox__initHandleFromCast(buf0);
        mInputTextFace__initHandleFromCast(buf1, arg3);
        func_002AC440(buf0[0], buf1);
        mInputTextFaceHandle__destroy(buf1, 2);
        mKeyboardBoxHandle__destroy(buf0, 2);
    }
}
