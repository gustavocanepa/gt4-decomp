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

extern "C" void hArray__initHandleFromCast(void *);
extern "C" void func_002EECD8(void *, s32, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void hArrayHandle__destroy(void *, s32);

extern "C" void adhoc__unshift(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    if (arg2 == 0x1) {
        hArray__initHandleFromCast(buf0);
        p_s2 = buf1;
        func_002EECD8(p_s2, buf0[0], arg3);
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
        RefHandle__destroy_00309378(p_s2, 0x2);
        hArrayHandle__destroy(buf0, 0x2);
    }
}
