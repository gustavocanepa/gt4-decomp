#include "types.h"

extern "C" void mManager__initHandleFromCast(s32 *arg0);
extern "C" void mComposite__initHandleFromCast(s32 *arg0, s32 arg1);
extern "C" void func_00212ED0(s32 arg0, s32 *arg1);
extern "C" void mCompositeHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mManagerHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MManager__registerPrototypes(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 == 1) {
        s32 buf0[4];
        s32 buf1[4];

        mManager__initHandleFromCast(buf0);
        mComposite__initHandleFromCast(buf1, arg3);
        func_00212ED0(buf0[0], buf1);
        mCompositeHandle__destroy(buf1, 2);
        mManagerHandle__destroy(buf0, 2);
    }
}
