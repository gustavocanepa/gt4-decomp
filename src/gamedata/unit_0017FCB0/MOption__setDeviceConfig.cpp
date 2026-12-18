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

extern "C" void mOption__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" s32 func_00314AD8(s32);
extern "C" void func_0018FD00(s32, s32, s32, s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void mOptionHandle__destroy(void *, s32);

extern "C" void MOption__setDeviceConfig(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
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
        v_s4 = 0;
        mOption__initHandleFromCast(buf0);
        p_s3 = buf1;
        hInt__initHandleFromCast(p_s3, arg3);
        p_s2 = buf2;
        hString__initHandleFromCast(p_s2, (char **)(arg3 + 1));
        p_s0 = buf3;
        if (!((arg2 < 0x3))) {
            hInt__initHandleFromCast(p_s0, (char **)(arg3 + 2));
            v_s4 = adhoc__readWordAt0x10_002FE250(*p_s0);
            HInt__dtor(p_s0, 0x2);
        }
        v_s1 = buf0[0];
        v_s0 = adhoc__readWordAt0x10_002FE250(*p_s3);
        func_0018FD00(v_s1, v_s0, func_00314AD8(*p_s2), v_s4);
        hStringHandle__destroy(p_s2, 0x2);
        HInt__dtor(p_s3, 0x2);
        mOptionHandle__destroy(buf0, 0x2);
    }
}
