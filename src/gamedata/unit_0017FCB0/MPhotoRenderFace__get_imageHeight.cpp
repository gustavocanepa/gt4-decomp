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

extern "C" void mPhotoRenderFace__initHandleFromCast(void *);
extern "C" void mPhotoRenderFaceHandle__destroy(void *, s32);
extern "C" void adhoc__boxFloat(void *, f32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HFloat__dtor(void *, s32);

struct MPhotoRenderFace__get_imageHeight_v_s0 {
    char pad0[0x14];
    s32 unk14;
    char pad1[0x4];
    s32 unk1C;
};

extern "C" void MPhotoRenderFace__get_imageHeight(s32 *arg0) {
    s32 buf0[4];
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    f32 f;

    mPhotoRenderFace__initHandleFromCast(buf0);
    v_s0 = *(s32 *)((char *)buf0[0] + 0xEC);
    mPhotoRenderFaceHandle__destroy(buf0, 0x2);
    f = 0.0f;
    if (v_s0 != 0) {
        f = (f32)(((struct MPhotoRenderFace__get_imageHeight_v_s0 *)v_s0)->unk14 *
                  ((struct MPhotoRenderFace__get_imageHeight_v_s0 *)v_s0)->unk1C);
    }
    adhoc__boxFloat(buf0, f);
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
    HFloat__dtor(buf0, 0x2);
}
