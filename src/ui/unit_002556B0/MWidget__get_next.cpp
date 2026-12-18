#include "types.h"

extern "C" void mWidget__initHandleFromCast(s32 *arg0);
extern "C" s32 ui__readWordAt0x5C_0025C300(s32 arg0);
extern "C" void RefHandle__initRetained_00309348(s32 *arg0, s32 *arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void RefHandle__destroy_00309378(s32 *arg0, s32 arg1);
extern "C" void mWidgetHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MWidget__get_next(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 temp;
    s32 *ptemp = &temp;
    s32 newVal;
    s32 oldVal;

    mWidget__initHandleFromCast(p1);
    temp = ui__readWordAt0x5C_0025C300(*p1);
    RefHandle__initRetained_00309348(buf0, ptemp);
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
    RefHandle__destroy_00309378(buf0, 2);
    mWidgetHandle__destroy(p1, 2);
}
