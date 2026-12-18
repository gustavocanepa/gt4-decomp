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

extern "C" void mMemoryCardManager__initHandleFromCast(void *);
extern "C" void mMemoryCardManagerHandle__destroy(void *, s32);
extern "C" void mMemoryCardFile__structor_0(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mMemoryCardFileHandle__destroy(void *, s32);

extern "C" void MMemoryCardManager__get_autoloadPlayList(s32 *arg0) {
    s32 buf0[4];
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    mMemoryCardManager__initHandleFromCast(buf0);
    v_s0 = *(s32 *)((char *)buf0[0] + 0x24);
    mMemoryCardManagerHandle__destroy(buf0, 0x2);
    if (v_s0 != 0) {
        mMemoryCardFile__structor_0(buf0, v_s0);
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
        mMemoryCardFileHandle__destroy(buf0, 0x2);
    }
}
