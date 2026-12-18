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

extern "C" void * mGameInputButton__initHandleFromCast(void *);
extern "C" void * adhoc__boxInt(void *, u8);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mGameInputButtonHandle__destroy(void *, s32);

extern "C" void MGameInputButton__get_buttons(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    mGameInputButton__initHandleFromCast(buf0);
    p_s2 = buf1;
    adhoc__boxInt(p_s2, *(u8 *)((char *)buf0[0] + 0x14));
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
    mGameInputButtonHandle__destroy(buf0, 0x2);
}
