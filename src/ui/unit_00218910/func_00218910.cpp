#include "types.h"

struct S {
    char pad0[4];
    char *vtbl;
};

struct VE {
    s16 delta;
    s16 index;
    s32 (*fn)(void *);
};

extern "C" int ui__readWordAt0xA4_00206868(S *arg0);
extern "C" u32 ui__readWordAt0xA0(S *arg0);
extern "C" s32 ui__readWordAt0x5C_0025C300(S *arg0);
extern "C" void ui__setBit12At0x98(S *arg0, s32 arg1);
extern "C" s32 adhoc__readWordAt0x20_003065A8(S *arg0);

extern "C" void func_00218910(S *arg0) {
    S *p;
    u32 t;
    VE *e = (VE *)(arg0->vtbl + 0x1B0);

    if (e->fn((void *)((char *)arg0 + e->delta)) != 0) {
        t = (u32)adhoc__readWordAt0x20_003065A8(arg0);
        ui__setBit12At0x98(arg0, ui__readWordAt0xA0(arg0) < t);
        p = (S *)ui__readWordAt0xA4_00206868(arg0);
        if (p != 0) {
            do {
                func_00218910(p);
                p = (S *)ui__readWordAt0x5C_0025C300(p);
            } while (p != 0);
        }
    } else {
        ui__setBit12At0x98(arg0, adhoc__readWordAt0x20_003065A8(arg0) != 0);
    }
}
