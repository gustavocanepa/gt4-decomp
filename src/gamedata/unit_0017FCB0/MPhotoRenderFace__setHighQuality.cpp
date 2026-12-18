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

extern "C" void mPhotoRenderFace__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void gamedata__writeWordAt0x18Via0xA0(s32, s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mPhotoRenderFaceHandle__destroy(void *, s32);

extern "C" void MPhotoRenderFace__setHighQuality(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s1;
    s32 v_s0;
    mPhotoRenderFace__initHandleFromCast(buf0);
    p_s1 = buf2;
    v_s0 = buf0[0];
    hInt__initHandleFromCast(p_s1, arg3);
    gamedata__writeWordAt0x18Via0xA0(v_s0, adhoc__readWordAt0x10_002FE250(*p_s1) != 0);
    HInt__dtor(p_s1, 0x2);
    mPhotoRenderFaceHandle__destroy(buf0, 0x2);
}
