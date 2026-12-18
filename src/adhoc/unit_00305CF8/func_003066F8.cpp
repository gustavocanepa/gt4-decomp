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

extern "C" void * hModuleHandle__initRetained(void *, void *);
extern "C" s32 adhoc__add0x10ToInput_00305548(s32);
extern "C" void * hStaticValue__allocateHandle(void *, s32, void *);
extern "C" void func_003065F0(void *, void *);
extern "C" void RefHandle__destroy_00311790(void *, s32);
extern "C" void func_00305678(s32, void *);
extern "C" void hModuleHandle__destroy(void *, s32);

extern "C" void func_003066F8(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s0;
    s32 t1;
    buf2[0] = (s32)arg1;
    hModuleHandle__initRetained(buf0, buf2);
    t1 = adhoc__add0x10ToInput_00305548(buf0[0]);
    p_s0 = buf1;
    hStaticValue__allocateHandle(p_s0, t1, buf0);
    func_003065F0(arg0, p_s0);
    RefHandle__destroy_00311790(p_s0, 0x2);
    func_00305678(buf0[0], arg0);
    hModuleHandle__destroy(buf0, 0x2);
}
