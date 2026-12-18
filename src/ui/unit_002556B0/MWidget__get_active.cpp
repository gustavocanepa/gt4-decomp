#include "types.h"

extern "C" void mWidgetHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mWidget__initHandleFromCast(s32 *arg0);
extern "C" s32 ui__maskWordAt0x98With0x1(s32 arg0);
extern "C" void HInt__dtor(s32 *arg0, s32 arg1);
extern "C" void adhoc__boxInt(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MWidget__get_active(s32 *arg0) {
    s32 sp[4];
    s32 sp10[4];
    s32 *p1;
    s32 temp_a0;
    s32 temp_s0;

    mWidget__initHandleFromCast(sp);
    {
        s32 t = ui__maskWordAt0x98With0x1(sp[0]) != 0;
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
    mWidgetHandle__destroy(sp, 2);
}
