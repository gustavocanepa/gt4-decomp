#include "types.h"

extern s32 mCourseRecord__ClassID_;

extern "C" void mCourseRecord__InitClass(s32 arg0);

extern "C" void mCourseRecord__registerScriptClass(void) {
    mCourseRecord__InitClass(mCourseRecord__ClassID_);
}
