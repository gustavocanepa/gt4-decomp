#include "types.h"

struct Lst {
    char pad0[0x14];
    s32 *items;
    char pad1[0x8];
    s32 count;
};

struct Owner {
    char pad0[0x2C];
    Lst *lst;
};

extern "C" void RefHandle__initEmpty_0030BB18(void *a0);
extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void mNilConst__execute(void *arg0, Owner *arg1) {
    s32 buf[4];
    Lst *s2;
    s32 *s1;

    RefHandle__initEmpty_0030BB18(buf);
    s2 = arg1->lst;
    s1 = &s2->items[s2->count];
    if (s1 != buf) {
        s32 v = buf[0];
        if (v != 0) {
            RefCounter__retain(v);
        }
        s32 old = *s1;
        if (old != 0) {
            RefCounter__release(old);
        }
        *s1 = v;
    }
    s2->count = s2->count + 1;
    RefHandle__destroy_00309378(buf, 2);
}
