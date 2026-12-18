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

extern "C" void mNetwork__initHandleFromCast(void *);
extern "C" s32 func_001F5258(s32);
extern "C" void mNetworkHandle__destroy(void *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MNetwork__gameTime(s32 *arg0) {
    s32 buf0[4];
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    mNetwork__initHandleFromCast(buf0);
    v_s0 = func_001F5258(buf0[0]);
    mNetworkHandle__destroy(buf0, 0x2);
    if (v_s0 != -0x1) {
        adhoc__boxInt(buf0, v_s0);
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
