#include "types.h"

extern s32 mRaceCourseMapFace__ClassID_;

extern "C" void mRaceCourseMapFace__registerNatives(s32 arg0);

extern "C" void mRaceCourseMapFace__registerScriptClass(void) {
    mRaceCourseMapFace__registerNatives(mRaceCourseMapFace__ClassID_);
}
