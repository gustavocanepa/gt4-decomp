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

extern "C" void mLoggerControl__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mLoggerControlHandle__destroy(void *, s32);

struct MLoggerControl__setSpeedAverage_v_s1 {
    char pad0[0x94];
    s32 unk94;
};
struct MLoggerControl__setSpeedAverage_arg3 {
    char pad0[0x4];
    s32 unk4;
};

extern "C" void MLoggerControl__setSpeedAverage(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s0;
    s32 v_s1;
    if (arg2 >= 0x2) {
        mLoggerControl__initHandleFromCast(buf0);
        p_s0 = buf1;
        hInt__initHandleFromCast(p_s0, arg3);
        v_s1 = adhoc__readWordAt0x10_002FE250(*p_s0);
        HInt__dtor(p_s0, 0x2);
        v_s1 = (v_s1 << 2);
        v_s1 = (v_s1 + buf0[0]);
        ((struct MLoggerControl__setSpeedAverage_v_s1 *)v_s1)->unk94 = ((struct MLoggerControl__setSpeedAverage_arg3 *)arg3)->unk4;
        mLoggerControlHandle__destroy(buf0, 0x2);
    }
}
