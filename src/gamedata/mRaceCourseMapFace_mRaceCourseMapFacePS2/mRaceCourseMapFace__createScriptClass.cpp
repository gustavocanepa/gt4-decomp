#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mRaceCourseMapFace__ClassID_;

extern "C" void mRaceCourseMapFace__createScriptClass(void) {
    mRaceCourseMapFace__ClassID_ = adhoc__createClassRecord();
}
