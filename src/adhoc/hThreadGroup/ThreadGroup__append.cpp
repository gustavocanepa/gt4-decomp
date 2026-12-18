#include "types.h"

extern "C" void hThreadGroup__initHandleFromCast(s32 *arg0);
extern "C" void hThread__initHandleFromCast(s32 *arg0, s32 arg1);
extern "C" void func_00323088(s32 arg0, s32 *arg1);
extern "C" void hThreadHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void hThreadGroupHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void ThreadGroup__append(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 == 1) {
        s32 buf0[4];
        s32 buf1[4];

        hThreadGroup__initHandleFromCast(buf0);
        hThread__initHandleFromCast(buf1, arg3);
        func_00323088(buf0[0], buf1);
        hThreadHandle__destroy(buf1, 2);
        hThreadGroupHandle__destroy(buf0, 2);
    }
}
