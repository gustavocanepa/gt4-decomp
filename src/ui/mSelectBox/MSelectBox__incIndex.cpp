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

extern "C" void func_002D8AB0(void *, s32);
extern "C" void func_002D8B08(void *, void *);
extern "C" s32 func_002DB188(s32, s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void func_002FC8C8(void *, void *);
extern "C" s32 func_002FE250(s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MSelectBox__incIndex(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s3;
    s32 var_s0;
    s32 newVal;
    s32 oldVal;
    func_002D8B08(buf0, arg1);
    var_s0 = 1;
    if (arg2 > 0) {
        p_s3 = buf1;
        func_002FC8C8(p_s3, arg3);
        var_s0 = func_002FE250(p_s3[0]);
        HInt__dtor(p_s3, 0x2);
    } else {
        p_s3 = buf1;
    }
    adhoc__boxInt(p_s3, func_002DB188(buf0[0], var_s0) != 0);
    if (arg0 != p_s3) {
        newVal = *p_s3;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(p_s3, 0x2);
    func_002D8AB0(buf0, 0x2);
}
