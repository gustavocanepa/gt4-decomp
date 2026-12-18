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

extern "C" void mGame__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mGameHandle__destroy(void *, s32);

struct func_00165E68_v_s0 {
    char pad0[0xD4];
    s32 unkD4;
};

extern "C" void MGame__set_last_record(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 v_s0;
    s32 t1;
    mGame__initHandleFromCast(buf0);
    p_s1 = buf1;
    v_s0 = *(s32 *)((char *)buf0[0] + 0x10);
    hInt__initHandleFromCast(p_s1, arg3);
    v_s0 = (0x3a368 + v_s0);
    t1 = adhoc__readWordAt0x10_002FE250(*p_s1);
    ((struct func_00165E68_v_s0 *)v_s0)->unkD4 = t1;
    HInt__dtor(p_s1, 0x2);
    mGameHandle__destroy(buf0, 0x2);
}
