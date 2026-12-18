#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mCourseRecord__ClassID_;

extern "C" void mCourseRecord__createScriptClass(void) {
    mCourseRecord__ClassID_ = adhoc__createClassRecord();
}
