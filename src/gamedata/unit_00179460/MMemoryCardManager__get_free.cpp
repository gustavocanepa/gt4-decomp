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

struct Outer_001D2810;

extern "C" void *mMemoryCardManager__initHandleFromCast(void *);
extern "C" s32 media__dispatchVtableEntry6Via0x30(struct Outer_001D2810 *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mMemoryCardManagerHandle__destroy(void *, s32);

extern "C" void MMemoryCardManager__get_free(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    s32 v;
    s32 r;
    mMemoryCardManager__initHandleFromCast(buf0);
    v = media__dispatchVtableEntry6Via0x30((struct Outer_001D2810 *)*(s32 *)((char *)buf0[0] + 0x20)) - 2;
    r = 0;
    if (v >= 0) {
        r = v;
    }
    p_s2 = buf1;
    adhoc__boxInt(p_s2, r);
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
}
