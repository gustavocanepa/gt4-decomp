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

extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void mCarFace__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void func_0013ACC8(s32, s32);
extern "C" void mCarFaceHandle__destroy(void *, s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MCarFace__set_debug_display(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s0;
    s32 v_s1;
    if (arg2 > 0) {
        hInt__initHandleFromCast(buf0, arg3);
        p_s0 = buf1;
        mCarFace__initHandleFromCast(p_s0, arg1);
        v_s1 = *p_s0;
        func_0013ACC8(v_s1, adhoc__readWordAt0x10_002FE250(buf0[0]) != 0);
        mCarFaceHandle__destroy(p_s0, 0x2);
        HInt__dtor(buf0, 0x2);
    }
}
