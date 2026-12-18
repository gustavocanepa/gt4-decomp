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

extern "C" void mRunViewer__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mRunViewerHandle__destroy(void *, s32);

extern "C" void MRunViewer__setEntryCarColorIndex(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s2;
    s32 *p_s1;
    s32 v_s3;
    s32 v_s0;
    s32 t1;
    if (arg2 >= 0x2) {
        mRunViewer__initHandleFromCast(buf0);
        p_s2 = buf1;
        hInt__initHandleFromCast(p_s2, arg3);
        p_s1 = buf2;
        hInt__initHandleFromCast(p_s1, (char *)arg3 + 0x4);
        v_s3 = *(s32 *)((char *)buf0[0] + 0x10);
        v_s0 = adhoc__readWordAt0x10_002FE250(*p_s2);
        t1 = adhoc__readWordAt0x10_002FE250(*p_s1);
        *(s32 *)((char *)(((((v_s0 << 4) + v_s0) << 2) + v_s3)) + 0x40) = t1;
        HInt__dtor(p_s1, 0x2);
        HInt__dtor(p_s2, 0x2);
        mRunViewerHandle__destroy(buf0, 0x2);
    }
}
