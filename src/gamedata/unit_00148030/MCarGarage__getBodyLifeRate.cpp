#include "types.h"

extern "C" void func_0013BDC0(void *, void *);
extern "C" s32 func_00147D80(s32);
extern "C" void func_0013BD68(void *, s32);
extern "C" f32 func_00343A80(s32);
extern "C" void adhoc__boxFloat(void *, f32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HFloat__dtor(void *, s32);

extern "C" void MCarGarage__getBodyLifeRate(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    func_0013BDC0(buf0, arg1);
    v_s0 = func_00147D80(buf0[0]) + 0x4A0;
    func_0013BD68(buf0, 0x2);
    adhoc__boxFloat(buf0, func_00343A80(v_s0));
    if (arg0 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HFloat__dtor(buf0, 0x2);
}
