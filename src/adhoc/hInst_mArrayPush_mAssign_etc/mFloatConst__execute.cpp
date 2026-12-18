#include "types.h"

struct func_0031B688_arg0 {
    char pad0[0x8];
    f32 unk8;
};

struct func_0031B688_sub {
    char pad0[0x14];
    s32 *arr;
    char pad1[0x8];
    s32 cnt;
};

struct func_0031B688_arg1 {
    char pad0[0x2C];
    struct func_0031B688_sub *sub;
};

extern "C" void HFloat__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__boxFloat(void *arg0, f32 fparg0);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void mFloatConst__execute(void *arg0, void *arg1) {
    s32 buf0[4];
    s32 newVal;
    s32 oldVal;
    struct func_0031B688_sub *sub;
    s32 *slot;

    adhoc__boxFloat(buf0, ((struct func_0031B688_arg0 *)arg0)->unk8);
    sub = ((struct func_0031B688_arg1 *)arg1)->sub;
    slot = sub->arr + sub->cnt;
    if (slot != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *slot;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *slot = newVal;
    }
    sub->cnt = sub->cnt + 1;
    HFloat__dtor(buf0, 2);
}
