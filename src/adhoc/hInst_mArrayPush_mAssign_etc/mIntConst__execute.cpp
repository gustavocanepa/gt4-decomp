#include "types.h"

struct RefCounter;

struct func_0031C018_arg0 {
    char pad0[0x8];
    void *unk8;
};

struct func_0031C018_sub {
    char pad0[0x14];
    s32 *arr;
    char pad1[0x8];
    s32 cnt;
};

struct func_0031C018_arg1 {
    char pad0[0x2C];
    struct func_0031C018_sub *sub;
};

extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void mIntConst__execute(void *arg0, void *arg1) {
    s32 buf0[4];
    s32 newVal;
    s32 oldVal;
    struct func_0031C018_sub *sub;
    s32 *slot;

    adhoc__boxInt(buf0, ((struct func_0031C018_arg0 *)arg0)->unk8);
    sub = ((struct func_0031C018_arg1 *)arg1)->sub;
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
    HInt__dtor(buf0, 2);
}
