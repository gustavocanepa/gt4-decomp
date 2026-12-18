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

extern "C" void func_002ECDE0(void *);
extern "C" void hModuleHandle__initRetained(void *, void *);
extern "C" s32 func_002EB7A0(s32, void *, void *);
extern "C" void hModuleHandle__destroy(void *, s32);
extern "C" void RefHandle__destroy_002EA590(void *, s32);

extern "C" s32 func_00305CF8(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s0;
    s32 v_s1;
    func_002ECDE0(buf0);
    p_s0 = buf1;
    buf2[0] = (s32)arg0;
    hModuleHandle__initRetained(p_s0, buf2);
    v_s1 = func_002EB7A0(buf0[0], arg1, p_s0);
    hModuleHandle__destroy(p_s0, 0x2);
    RefHandle__destroy_002EA590(buf0, 0x2);
    return v_s1;
}
