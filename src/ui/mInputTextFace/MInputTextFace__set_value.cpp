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

extern "C" void mInputTextFace__initHandleFromCast(void *);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__add0x10ToInput_00314920(s32);
extern "C" void func_002A7F40(s32, s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void mInputTextFaceHandle__destroy(void *, s32);

extern "C" void MInputTextFace__set_value(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 v_s0;
    if (arg2 > 0) {
        mInputTextFace__initHandleFromCast(buf0);
        p_s1 = buf1;
        hString__initHandleFromCast(p_s1, arg3);
        v_s0 = buf0[0];
        func_002A7F40(v_s0, adhoc__add0x10ToInput_00314920(*p_s1));
        hStringHandle__destroy(p_s1, 0x2);
        mInputTextFaceHandle__destroy(buf0, 0x2);
    }
}
