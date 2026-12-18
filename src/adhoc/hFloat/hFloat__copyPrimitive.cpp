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

extern char D_0069D858[];
extern "C" s32 adhoc__allocateAligned(s32, s32, void *);
extern "C" void hFloat__structor_1(s32, void *);
extern "C" void RefHandle__initRetained_002F7B38(void *, void *);
extern "C" void RefHandle__copyRetained_00309360(void *, void *);
extern "C" void HFloat__dtor(void *, s32);

extern "C" void * hFloat__copyPrimitive(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 v_s0;
    p_s1 = buf1;
    v_s0 = adhoc__allocateAligned(0x14, 0x4, &D_0069D858);
    hFloat__structor_1(v_s0, arg1);
    buf1[0] = v_s0;
    RefHandle__initRetained_002F7B38(buf0, p_s1);
    RefHandle__copyRetained_00309360(arg0, buf0);
    HFloat__dtor(buf0, 0x2);
    return arg0;
}
