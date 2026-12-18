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

extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void hNil__op_eq(s32 *arg0, void *arg1, s32 arg2, char **arg3, s32 *arg4) {
    s32 buf0[4];
    s32 newVal;
    s32 oldVal;
    adhoc__boxInt(buf0, ((unsigned)(*(s32 *)(char *)arg2 ^ *(s32 *)(char *)arg4) < 0x1));
    if (arg1 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *(s32 *)arg1;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *(s32 *)arg1 = newVal;
    }
    HInt__dtor(buf0, 0x2);
}
