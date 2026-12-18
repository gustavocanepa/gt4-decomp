#include "types.h"

struct Vec4 {
    f32 v[4];
};

extern "C" void mRaceCourseMapFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mRaceCourseMapFaceHandle__destroy(void *arg0, s32 arg1);
extern "C" struct Vec4 *func_002030E8(struct Vec4 *arg0, struct Vec4 *arg1);
extern "C" void mColorObjectHandle__destroy(void *arg0, s32 arg1);
extern "C" void mColorObject__initHandleFromCast(void *arg0, s32 arg1);
extern "C" void mColorObject__allocateHandle_00204558(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void MRaceCourseMapFace__get_sector_color(s32 *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 newVal;
    s32 oldVal;

    mRaceCourseMapFace__initHandleFromCast(buf0, arg1);
    if (arg2 == 0) {
        s32 *p = buf1;
        mColorObject__allocateHandle_00204558(p, buf0[0] + 0xB0);
        if (arg0 != p) {
            newVal = *p;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        mColorObjectHandle__destroy(p, 2);
    } else if (arg2 == 1) {
        s32 *p = buf1;
        mColorObject__initHandleFromCast(p, arg3);
        func_002030E8((struct Vec4 *)((char *)buf0[0] + 0xB0),
                      (struct Vec4 *)((char *)p[0] + 0x10));
        mColorObjectHandle__destroy(p, 2);
    }
    mRaceCourseMapFaceHandle__destroy(buf0, 2);
}
