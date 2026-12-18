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

extern "C" void func_002FC8C8(void *, void *);
extern "C" void func_0020A538(void *, void *);
extern "C" s32 func_002FE250(s32);
extern "C" void func_0020A8D0(void *, s32, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void func_00208F18(void *, s32);
extern "C" void func_0020A4E0(void *, s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MDomNodeList__op_elem(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s3;
    s32 *p_s2;
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    func_002FC8C8(buf0, arg3);
    p_s3 = buf2;
    p_s2 = buf1;
    if (buf0[0] != 0) {
        func_0020A538(p_s3, arg1);
        v_s0 = *p_s3;
        func_0020A8D0(p_s2, v_s0, func_002FE250(buf0[0]));
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        func_00208F18(p_s2, 0x2);
        func_0020A4E0(p_s3, 0x2);
    }
    HInt__dtor(buf0, 0x2);
}
