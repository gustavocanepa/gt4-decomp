#include "types.h"

struct RefCounter;

struct func_0032DA40_self {
    char pad0[0xC];
    void (*fn)(void *, s32, s32, s32);
};

struct func_0032DA40_sub {
    char pad0[0x14];
    s32 *arr;
    char pad1[0x8];
    s32 cnt;
};

struct func_0032DA40_owner {
    char pad0[0x2C];
    struct func_0032DA40_sub *sub;
};

extern "C" void RefHandle__initEmpty_0030BB18(void *a0);
extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void hBuiltinMethod__call_const_2(void *arg0, void **arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 buf0[4];
    s32 newVal;
    s32 oldVal;
    struct func_0032DA40_sub *sub;
    s32 *slot;

    RefHandle__initEmpty_0030BB18(buf0);
    ((struct func_0032DA40_self *)arg0)->fn(buf0, arg2, arg3, arg4);
    sub = ((struct func_0032DA40_owner *)*arg1)->sub;
    slot = sub->arr + sub->cnt;
    if (slot != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *slot;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *slot = newVal;
    }
    sub->cnt = sub->cnt + 1;
    RefHandle__destroy_00309378(buf0, 2);
}
