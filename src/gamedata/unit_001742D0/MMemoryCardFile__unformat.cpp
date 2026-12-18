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

extern "C" void * mMemoryCardManager__initHandleFromCast(void *, void *);
extern "C" s32 func_001CC8F8(s32);
extern "C" void * adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mMemoryCardManagerHandle__destroy(void *, s32);

extern "C" void MMemoryCardFile__unformat(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mMemoryCardManager__initHandleFromCast(buf0, arg3);
        t1 = func_001CC8F8(*(s32 *)((char *)buf0[0] + 0x1c));
        p_s2 = buf1;
        adhoc__boxInt(p_s2, t1 != 0);
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s2, 0x2);
        mMemoryCardManagerHandle__destroy(buf0, 0x2);
    } else {
        adhoc__boxInt(buf0, 0);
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
}
