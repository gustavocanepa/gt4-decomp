#include "types.h"

struct Obj { char pad[0x20]; s32 p20; };

extern "C" s32 *func_001792D8(s32 *arg0);
extern "C" s32 func_001D2840(s32 arg0);
extern "C" void adhoc__boxInt(s32 *arg0, s32 arg1);
extern "C" void HInt__dtor(s32 *arg0, int arg1);
extern "C" void func_00179280(s32 *arg0, int arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MMemoryCardManager__isConnect(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1;
    s32 n;
    s32 newVal;
    s32 oldVal;

    func_001792D8(buf0);
    n = func_001D2840(((Obj *)buf0[0])->p20);
    p1 = buf1;
    adhoc__boxInt(p1, n != 0);
    if (arg0 != p1) {
        newVal = *p1;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(p1, 2);
    func_00179280(buf0, 2);
}
