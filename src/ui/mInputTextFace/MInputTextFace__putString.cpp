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
extern "C" void mInputTextFace__initHandleFromCast(void *, void *);
extern "C" s32 func_00314AD8(s32);
extern "C" void func_002A7A40(s32, s32);
extern "C" void mInputTextFaceHandle__destroy(void *, s32);
extern "C" void hStringHandle__destroy(void *, s32);

extern "C" void MInputTextFace__putString(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s0;
    s32 v_s1;
    if (arg2 > 0) {
        hString__initHandleFromCast(buf0, arg3);
        p_s0 = buf1;
        mInputTextFace__initHandleFromCast(p_s0, arg1);
        v_s1 = *p_s0;
        func_002A7A40(v_s1, func_00314AD8(buf0[0]));
        mInputTextFaceHandle__destroy(p_s0, 0x2);
        hStringHandle__destroy(buf0, 0x2);
    }
}
