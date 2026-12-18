#include "types.h"

extern "C" void mCarModel__initHandleFromCast(s32 *arg0);
extern "C" s32 gamedata__readWordAt0x90(s32 arg0);
extern "C" void adhoc__boxInt(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void HInt__dtor(s32 *arg0, s32 arg1);
extern "C" void mCarModelHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MCarModel__get_independent(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 newVal;
    s32 oldVal;

    mCarModel__initHandleFromCast(p1);
    adhoc__boxInt(buf0, gamedata__readWordAt0x90(*p1));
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
    mCarModelHandle__destroy(p1, 2);
}
