#include "types.h"

extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, s32 arg1);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32 arg0);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);
extern "C" f32 func_00579398(f32 fparg0);

extern "C" void MRandom__getValue(s32 *arg0, s32 unused1, s32 arg2, s32 arg3) {
    s32 buf0[4];
    s32 s0;
    s32 s1;
    s32 newVal;
    s32 oldVal;
    if (arg2 >= 2) {
        hInt__initHandleFromCast(buf0, arg3);
        s1 = adhoc__readWordAt0x10_002FE250(buf0[0]);
        HInt__dtor(buf0, 2);
        hInt__initHandleFromCast(buf0, arg3 + 4);
        s0 = adhoc__readWordAt0x10_002FE250(buf0[0]);
        HInt__dtor(buf0, 2);
        s0 = s0 - s1;
        f32 r = func_00579398((f32)s0);
        s32 sum = (s32)(r + (f32)s1);
        adhoc__boxInt(buf0, sum);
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
        HInt__dtor(buf0, 2);
    }
}
