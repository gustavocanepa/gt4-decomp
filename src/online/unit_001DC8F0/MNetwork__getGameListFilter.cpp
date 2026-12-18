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
extern "C" void func_001F49E0(void *, s32);
extern "C" void mNetworkHandle__destroy(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hArrayHandle__destroy(void *, s32);

extern "C" void MNetwork__getGameListFilter(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s0;
    s32 newVal;
    s32 oldVal;
    p_s0 = buf1;
    mNetwork__initHandleFromCast(p_s0);
    func_001F49E0(buf0, *p_s0);
    mNetworkHandle__destroy(p_s0, 0x2);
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
    hArrayHandle__destroy(buf0, 0x2);
}
