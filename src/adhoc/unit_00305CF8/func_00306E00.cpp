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

extern char D_0069DC80[];
extern "C" s32 adhoc__allocateAligned(s32, s32, void *);
extern "C" s32 HSymID__GetID(void *);
extern "C" void hModule__structor_0(s32, void *);
extern "C" void RefHandle__initRetained_00309348(void *, void *);

extern "C" void func_00306E00(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 v_s1;
    s32 t1;
    p_s2 = buf1;
    v_s1 = adhoc__allocateAligned(0x2c, 0x4, &D_0069DC80);
    t1 = HSymID__GetID(arg1);
    buf0[0] = t1;
    hModule__structor_0(v_s1, buf0);
    buf1[0] = v_s1;
    RefHandle__initRetained_00309348(arg0, p_s2);
}
