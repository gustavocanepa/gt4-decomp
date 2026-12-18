#include "types.h"

extern "C" void mMagnifyActorHandle__destroy(void *arg0, s32 arg1);
extern "C" void mMagnifyActor__initHandleFromCast(void *arg0);
extern "C" f32 func_002BA220(s32 arg0);
extern "C" void HFloat__dtor(s32 *arg0, s32 arg1);
extern "C" void adhoc__boxFloat(s32 *arg0, f32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MMagnifyActor__get_period(s32 *arg0) {
    s32 sp[4];
    s32 sp10[4];
    s32 *p1;
    s32 temp_a0;
    s32 temp_s0;

    mMagnifyActor__initHandleFromCast(sp);
    {
        f32 t = func_002BA220(sp[0]);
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
    mMagnifyActorHandle__destroy(sp, 2);
}
