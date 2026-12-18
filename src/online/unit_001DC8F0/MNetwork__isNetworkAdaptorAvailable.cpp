#include "types.h"

extern "C" void func_001DC650(s32 *arg0);
extern "C" s32 func_001F0E38(s32 arg0);
extern "C" void adhoc__boxInt(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void HInt__dtor(s32 *arg0, s32 arg1);
extern "C" void func_001DC5F8(s32 *arg0, s32 arg1);

extern "C" void MNetwork__isNetworkAdaptorAvailable(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 newVal;
    s32 oldVal;

    func_001DC650(p1);
    adhoc__boxInt(buf0, func_001F0E38(*p1) != 0);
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
    func_001DC5F8(p1, 2);
}
