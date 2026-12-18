#include "types.h"

extern s32 mCourseData__ClassID_;

extern "C" void mCourseData__InitClass(s32 arg0);

extern "C" void mCourseData__registerScriptClass(void) {
    mCourseData__InitClass(mCourseData__ClassID_);
}
