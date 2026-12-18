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
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" s32 func_0019AA18(s32, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mRenderContextHandle__destroy(void *, s32);
extern "C" void mPhotoRenderFaceHandle__destroy(void *, s32);

extern "C" void MPhotoRenderFace__isRendering(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 *p_s4;
    s32 *p_s3;
    s32 v_s1;
    s32 newVal;
    s32 oldVal;
    p_s4 = buf1;
    mPhotoRenderFace__initHandleFromCast(p_s4);
    p_s3 = buf3;
    v_s1 = *p_s4;
    mRenderContext__initHandleFromCast(p_s3, arg3);
    adhoc__boxInt(buf0, func_0019AA18(v_s1, *p_s3) != 0);
    if (arg0 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(buf0, 0x2);
    mRenderContextHandle__destroy(p_s3, 0x2);
    mPhotoRenderFaceHandle__destroy(p_s4, 0x2);
}
