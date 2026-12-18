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

extern "C" void * mMemoryCardManager__initHandleFromCast(void *);
extern "C" s32 media__dispatchVtableEntry6Via0x30(s32);
extern "C" void * adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mMemoryCardManagerHandle__destroy(void *, s32);

extern "C" void MMemoryCardManager__get_realFree(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    mMemoryCardManager__initHandleFromCast(buf0);
    t1 = media__dispatchVtableEntry6Via0x30(*(s32 *)((char *)buf0[0] + 0x20));
    p_s2 = buf1;
    adhoc__boxInt(p_s2, t1);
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
