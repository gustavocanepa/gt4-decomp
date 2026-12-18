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

extern "C" void mDemonstration__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void func_004345D8(s32, s32, s32, s32);
extern "C" void mDemonstrationHandle__destroy(void *, s32);

extern "C" void MDemonstration__initialize(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 v_s4;
    s32 *p_s3;
    s32 *p_s2;
    s32 *p_s0;
    s32 v_s1;
    s32 v_s0;
    if (!((arg2 < 0x2))) {
        v_s4 = 0x4;
        mDemonstration__initHandleFromCast(buf0);
        p_s3 = buf1;
        hInt__initHandleFromCast(p_s3, arg3);
        p_s2 = buf2;
        hInt__initHandleFromCast(p_s2, (char *)arg3 + 0x4);
        p_s0 = buf3;
        if (!((arg2 < 0x3))) {
            hInt__initHandleFromCast(p_s0, (char *)arg3 + 0x8);
            v_s4 = adhoc__readWordAt0x10_002FE250(*p_s0);
            HInt__dtor(p_s0, 0x2);
        }
        v_s1 = *(s32 *)((char *)buf0[0] + 0x10);
        v_s0 = adhoc__readWordAt0x10_002FE250(*p_s3);
        func_004345D8(v_s1, v_s0, adhoc__readWordAt0x10_002FE250(*p_s2), v_s4);
        HInt__dtor(p_s2, 0x2);
        HInt__dtor(p_s3, 0x2);
        mDemonstrationHandle__destroy(buf0, 0x2);
    }
}
