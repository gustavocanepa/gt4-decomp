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

extern "C" s32 ui__testBit12At0x98(void);
extern "C" s32 func_00305620(void *);
extern "C" void hModuleHandle__initRetained(void *, void *);
extern "C" void func_002ECDE0(void *);
extern "C" void func_002EB7A0(s32, void *, void *);
extern "C" void RefHandle__destroy_002EA590(void *, s32);
extern "C" void func_00218910(void *);
extern "C" void hModuleHandle__destroy(void *, s32);

extern "C" void func_002189C8(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 t1;
    s32 *p_s0;
    if (ui__testBit12At0x98() != 0) {
        t1 = func_00305620(arg0);
        buf2[0] = t1;
        hModuleHandle__initRetained(buf0, buf2);
        p_s0 = buf1;
        func_002ECDE0(p_s0);
        func_002EB7A0(*p_s0, arg1, buf0);
        RefHandle__destroy_002EA590(p_s0, 0x2);
        func_00218910(arg0);
        hModuleHandle__destroy(buf0, 0x2);
    }
}
