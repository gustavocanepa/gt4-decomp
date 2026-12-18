#include "types.h"

struct Vec4;

extern "C" void mRaceCourseMapFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mRaceCourseMapFaceHandle__destroy(void *arg0, s32 arg1);
extern "C" Vec4 *func_002030E8(Vec4 *arg0, Vec4 *arg1);
extern "C" void mColorObjectHandle__destroy(void *arg0, s32 arg1);
extern "C" void mColorObject__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mColorObject__allocateHandle_00204558(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void MRaceCourseMapFace__get_course_color(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf2[4];
    s32 *p_s2;
    s32 *p_b1;
    s32 newVal;
    s32 oldVal;
    mRaceCourseMapFace__initHandleFromCast(buf0, arg1);
    if (arg2 == 0) {
        p_s2 = buf2;
        mColorObject__allocateHandle_00204558(p_s2, buf0[0] + 0xA0);
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        mColorObjectHandle__destroy(p_s2, 2);
    } else if (arg2 == 1) {
        p_b1 = buf2;
        mColorObject__initHandleFromCast(p_b1, arg3);
        func_002030E8((Vec4 *)(buf0[0] + 0xA0), (Vec4 *)(p_b1[0] + 0x10));
        mColorObjectHandle__destroy(p_b1, 2);
    }
    mRaceCourseMapFaceHandle__destroy(buf0, 2);
}
