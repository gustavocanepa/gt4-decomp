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

extern "C" void hModuleHandle__copyRetained(void *, s32);
extern "C" void func_00305678(s32, void *);
extern "C" void hModuleHandle__destroy(void *, s32);
extern "C" s32 adhoc__add0x10ToInput_00305548(s32);
extern "C" void hStaticValue__allocateHandle(void *, s32, s32);
extern "C" void RefHandle__copyRetained_00323B48(void *, void *);
extern "C" void RefHandle__destroy_00311790(void *, s32);
extern "C" void func_003065F0(void *, void *);
extern "C" void RefHandle__destroy_00323B60(void *, s32);

extern "C" void * func_00306638(s32 *arg0, void *arg1, s32 arg2) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s0;
    s32 t1;
    hModuleHandle__copyRetained(buf0, arg2);
    func_00305678(buf0[0], arg1);
    hModuleHandle__destroy(buf0, 0x2);
    t1 = adhoc__add0x10ToInput_00305548(*(s32 *)(char *)arg2);
    p_s0 = buf2;
    hStaticValue__allocateHandle(p_s0, t1, arg2);
    RefHandle__copyRetained_00323B48(buf0, p_s0);
    RefHandle__destroy_00311790(p_s0, 0x2);
    func_003065F0(arg1, buf0);
    RefHandle__copyRetained_00323B48(arg0, buf0);
    RefHandle__destroy_00323B60(buf0, 0x2);
    return arg0;
}
