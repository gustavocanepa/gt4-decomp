#include "types.h"

extern "C" void mCarGarage__initHandleFromCast(s32 *arg0, s32 arg1);
extern "C" void func_00145970(s32 arg0, s32 arg1);
extern "C" void mCarGarageHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MCarGarage__copyFrom(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 buf0[8];
    s32 buf1[4];

    if (arg2 > 0) {
        mCarGarage__initHandleFromCast(buf0, arg1);
        s32 val0 = buf0[0];
        s32 *p1 = buf1;
        mCarGarage__initHandleFromCast(p1, arg3);
        func_00145970(val0, p1[0]);
        mCarGarageHandle__destroy(p1, 2);
        mCarGarageHandle__destroy(buf0, 2);
    }
}
