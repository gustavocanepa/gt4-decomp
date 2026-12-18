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

extern "C" void hInt__initHandleFromCast(void *, s32);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void func_00427630(s32, s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MRunViewer__setRaceDebugFlag(s32 *arg0, void *arg1, s32 arg2) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s0;
    s32 v_s1;
    if (!(((s32)arg1 < 0x2))) {
        hInt__initHandleFromCast(buf0, arg2);
        p_s0 = buf1;
        hInt__initHandleFromCast(p_s0, arg2 + 0x4);
        v_s1 = adhoc__readWordAt0x10_002FE250(buf0[0]);
        func_00427630(v_s1, adhoc__readWordAt0x10_002FE250(*p_s0) != 0);
        HInt__dtor(p_s0, 0x2);
        HInt__dtor(buf0, 0x2);
    }
}
