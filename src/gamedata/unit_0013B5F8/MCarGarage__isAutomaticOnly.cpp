#include "types.h"

extern "C" void mCarGarageHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mCarGarage__initHandleFromCast(s32 *arg0);
extern "C" s32 func_001465B8(s32 arg0);
extern "C" void HInt__dtor(s32 *arg0, s32 arg1);
extern "C" void adhoc__boxInt(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MCarGarage__isAutomaticOnly(s32 *arg0) {
    s32 sp[4];
    s32 sp10[4];
    s32 *p1;
    s32 temp_a0;
    s32 temp_s0;

    mCarGarage__initHandleFromCast(sp);
    {
        s32 t = func_001465B8(sp[0]) != 0;
        p1 = sp10;
        adhoc__boxInt(p1, t);
    }
    if (arg0 != p1) {
        temp_s0 = *p1;
        if (temp_s0 != 0) {
            RefCounter__retain(temp_s0);
        }
        temp_a0 = *arg0;
        if (temp_a0 != 0) {
            RefCounter__release(temp_a0);
        }
        *arg0 = temp_s0;
    }
    HInt__dtor(p1, 2);
    mCarGarageHandle__destroy(sp, 2);
}
