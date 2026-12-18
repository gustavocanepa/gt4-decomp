#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mCourseData__ClassID_;

extern "C" void mCourseData__createScriptClass(void) {
    mCourseData__ClassID_ = adhoc__createClassRecord();
}
