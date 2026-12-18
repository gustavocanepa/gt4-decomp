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

extern "C" void mCarModel__initHandleFromCast(void *);
extern "C" void hFloat__initHandleFromCast(void *, void *);
extern "C" f32 adhoc__readFloatAt0x10(s32);
extern "C" void func_00154370(s32, f32);
extern "C" void HFloat__dtor(void *, s32);
extern "C" void mCarModelHandle__destroy(void *, s32);

extern "C" void MCarModel__set_alphaInterpolateSpeed(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s1;
    s32 v_s0;
    mCarModel__initHandleFromCast(buf0);
    p_s1 = buf2;
    v_s0 = buf0[0];
    hFloat__initHandleFromCast(p_s1, arg3);
    func_00154370(v_s0, adhoc__readFloatAt0x10(*p_s1));
    HFloat__dtor(p_s1, 0x2);
    mCarModelHandle__destroy(buf0, 0x2);
}
