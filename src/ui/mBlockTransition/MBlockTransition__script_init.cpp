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

extern "C" void mBlockTransition__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void func_0027B398(s32, s32, s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mBlockTransitionHandle__destroy(void *, s32);

extern "C" void MBlockTransition__script_init(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s2;
    s32 *p_s0;
    s32 v_s3;
    s32 v_s1;
    if (arg2 >= 0x2) {
        mBlockTransition__initHandleFromCast(buf0);
        p_s2 = buf1;
        hInt__initHandleFromCast(p_s2, arg3);
        p_s0 = buf2;
        hInt__initHandleFromCast(p_s0, (char **)(arg3 + 1));
        v_s3 = buf0[0];
        v_s1 = adhoc__readWordAt0x10_002FE250(*p_s2);
        func_0027B398(v_s3, v_s1, adhoc__readWordAt0x10_002FE250(*p_s0));
        HInt__dtor(p_s0, 0x2);
        HInt__dtor(p_s2, 0x2);
        mBlockTransitionHandle__destroy(buf0, 0x2);
    }
}
