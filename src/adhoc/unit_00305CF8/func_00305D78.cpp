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

extern char HSymbol__OP_MUL_00306FB8[];
extern "C" void func_002ECDE0(void *);
extern "C" void func_002EC260(void *, s32, void *);
extern "C" void func_00305DF8(void *, void *, void *);
extern "C" void hModuleHandle__destroy(void *, s32);
extern "C" void RefHandle__destroy_002EA590(void *, s32);

extern "C" void func_00305D78(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s0;
    func_002ECDE0(buf0);
    p_s0 = buf1;
    func_002EC260(p_s0, buf0[0], arg1);
    func_00305DF8(arg0, p_s0, &HSymbol__OP_MUL_00306FB8);
    hModuleHandle__destroy(p_s0, 0x2);
    RefHandle__destroy_002EA590(buf0, 0x2);
}
