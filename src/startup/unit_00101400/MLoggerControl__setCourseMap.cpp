#include "types.h"

extern "C" void mLoggerControl__initHandleFromCast(s32 *arg0);
extern "C" void mRaceCourseMapFace__initHandleFromCast(s32 *arg0, s32 arg1);
extern "C" void func_0011FF98(s32 arg0, s32 *arg1);
extern "C" void mRaceCourseMapFaceHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mLoggerControlHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MLoggerControl__setCourseMap(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 > 0) {
        s32 buf0[4];
        s32 buf1[4];

        mLoggerControl__initHandleFromCast(buf0);
        mRaceCourseMapFace__initHandleFromCast(buf1, arg3);
        func_0011FF98(buf0[0], buf1);
        mRaceCourseMapFaceHandle__destroy(buf1, 2);
        mLoggerControlHandle__destroy(buf0, 2);
    }
}
