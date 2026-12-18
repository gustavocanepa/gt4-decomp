#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" void * mGame__initHandleFromCast(void *);
extern "C" s32 func_0042FF48(s32);
extern "C" void mGameHandle__destroy(void *, s32);
extern "C" void * adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MGame__loadMenuStack(s32 *arg0) {
    s32 buf0[4];
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    mGame__initHandleFromCast(buf0);
    v_s0 = func_0042FF48((0x3a368 + *(s32 *)((char *)buf0[0] + 0x10)));
    mGameHandle__destroy(buf0, 0x2);
    adhoc__boxInt(buf0, v_s0 != 0);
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
    HInt__dtor(buf0, 0x2);
}
