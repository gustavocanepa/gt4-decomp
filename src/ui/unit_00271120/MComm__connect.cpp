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

extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void mComm__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__add0x10ToInput_00314920(s32);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" s32 func_00271C88(void *, s32, s32);
extern "C" void mCommHandle__destroy(void *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void hStringHandle__destroy(void *, s32);

extern "C" void MComm__connect(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s4;
    s32 *p_s2;
    char *v_s0;
    s32 v_s1;
    s32 v_s0_s32;
    s32 newVal;
    s32 oldVal;
    if (arg2 >= 0x2) {
        hString__initHandleFromCast(buf0, arg3);
        p_s4 = buf1;
        hInt__initHandleFromCast(p_s4, (char *)arg3 + 0x4);
        p_s2 = buf2;
        mComm__initHandleFromCast(p_s2, arg1);
        v_s0 = (char *)(*p_s2);
        v_s1 = adhoc__add0x10ToInput_00314920(buf0[0]);
        v_s0_s32 = func_00271C88(v_s0, v_s1, adhoc__readWordAt0x10_002FE250(*p_s4));
        mCommHandle__destroy(p_s2, 0x2);
        adhoc__boxInt(p_s2, v_s0_s32 != 0);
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
        HInt__dtor(p_s2, 0x2);
        HInt__dtor(p_s4, 0x2);
        hStringHandle__destroy(buf0, 0x2);
    }
}
