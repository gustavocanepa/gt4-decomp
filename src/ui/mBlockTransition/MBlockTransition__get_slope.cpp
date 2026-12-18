#include "types.h"

extern "C" void mBlockTransitionHandle__destroy(void *arg0, s32 arg1);
extern "C" void mBlockTransition__initHandleFromCast(void *arg0);
extern "C" f32 ui__readFloatAt0x28_0027B3F0(s32 arg0);
extern "C" void HFloat__dtor(s32 *arg0, s32 arg1);
extern "C" void adhoc__boxFloat(s32 *arg0, f32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MBlockTransition__get_slope(s32 *arg0) {
    s32 sp[4];
    s32 sp10[4];
    s32 *p1;
    s32 temp_a0;
    s32 temp_s0;

    mBlockTransition__initHandleFromCast(sp);
    {
        f32 t = ui__readFloatAt0x28_0027B3F0(sp[0]);
        p1 = sp10;
        adhoc__boxFloat(p1, t);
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
    HFloat__dtor(p1, 2);
    mBlockTransitionHandle__destroy(sp, 2);
}
