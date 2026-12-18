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

extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void mRenderContextHandle__destroy(void *, s32);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void mOptionMenu__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void func_002C9898(s32, s32, s32);
extern "C" void mOptionMenuHandle__destroy(void *, s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MOptionMenu__setIndex(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 v_s2;
    s32 *p_s0;
    s32 v_s1;
    if (arg2 >= 0x2) {
        v_s2 = 0;
        if (*arg3 != 0) {
            mRenderContext__initHandleFromCast(buf0, arg3);
            v_s2 = buf0[0];
            mRenderContextHandle__destroy(buf0, 0x2);
        }
        hInt__initHandleFromCast(buf0, arg3 + 1);
        p_s0 = buf1;
        mOptionMenu__initHandleFromCast(p_s0, arg1);
        v_s1 = *p_s0;
        func_002C9898(v_s1, v_s2, adhoc__readWordAt0x10_002FE250(buf0[0]));
        mOptionMenuHandle__destroy(p_s0, 0x2);
        HInt__dtor(buf0, 0x2);
    }
}
