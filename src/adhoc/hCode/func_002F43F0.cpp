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

extern "C" void hThread__allocateHandle(void *);
extern "C" void hCode__initHandleFromCast(void *, void *);
extern "C" void RefHandle__initEmpty_0030BB18(void *);
extern "C" void hThread__execCode(void *, s32, void *, void *, s32, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void hCodeHandle__destroy(void *, s32);
extern "C" void hThreadHandle__destroy(void *, s32);

extern "C" void func_002F43F0(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 *p_s6;
    s32 *p_s5;
    s32 v_s0;
    s32 *p_s4;
    s32 newVal;
    s32 oldVal;
    hThread__allocateHandle(buf0);
    p_s6 = buf1;
    hCode__initHandleFromCast(p_s6, arg1);
    p_s5 = buf3;
    v_s0 = buf0[0];
    p_s4 = buf2;
    RefHandle__initEmpty_0030BB18(p_s5);
    hThread__execCode(p_s4, v_s0, p_s6, p_s5, arg2, arg3);
    if (arg0 != p_s4) {
        newVal = *p_s4;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    RefHandle__destroy_00309378(p_s4, 0x2);
    RefHandle__destroy_00309378(p_s5, 0x2);
    hCodeHandle__destroy(p_s6, 0x2);
    hThreadHandle__destroy(buf0, 0x2);
}
