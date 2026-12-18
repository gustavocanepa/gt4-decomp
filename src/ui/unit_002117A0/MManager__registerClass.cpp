#include "types.h"

extern "C" void mManager__initHandleFromCast(s32 *arg0);
extern "C" void hClass__initHandleFromCast(s32 *arg0, s32 arg1);
extern "C" void func_002127E8(s32 arg0, s32 *arg1);
extern "C" void hClassHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mManagerHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MManager__registerClass(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 == 1) {
        s32 buf0[4];
        s32 buf1[4];

        mManager__initHandleFromCast(buf0);
        hClass__initHandleFromCast(buf1, arg3);
        func_002127E8(buf0[0], buf1);
        hClassHandle__destroy(buf1, 2);
        mManagerHandle__destroy(buf0, 2);
    }
}
