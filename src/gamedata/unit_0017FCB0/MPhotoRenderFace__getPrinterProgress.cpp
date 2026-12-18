#include "types.h"

extern "C" void mPhotoRenderFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mRenderContext__initHandleFromCast(void *arg0, void *arg1);
extern "C" f32 func_0019AA50(s32 arg0, s32 arg1);
extern "C" void mRenderContextHandle__destroy(void *arg0, s32 arg1);
extern "C" void mPhotoRenderFaceHandle__destroy(void *arg0, s32 arg1);
extern "C" void adhoc__boxFloat(void *arg0, f32 fparg0);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);
extern "C" void HFloat__dtor(void *arg0, s32 arg1);

extern "C" void MPhotoRenderFace__getPrinterProgress(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 spare[4];
    s32 buf1[4];
    s32 *p0;
    s32 v_s2;
    s32 newVal;
    s32 oldVal;
    f32 fv;

    mPhotoRenderFace__initHandleFromCast(buf0, arg1);
    p0 = buf1;
    v_s2 = buf0[0];
    mRenderContext__initHandleFromCast(p0, arg3);
    fv = func_0019AA50(v_s2, p0[0]);
    mRenderContextHandle__destroy(p0, 2);
    mPhotoRenderFaceHandle__destroy(buf0, 2);
    adhoc__boxFloat(buf0, fv);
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
    HFloat__dtor(buf0, 2);
}
