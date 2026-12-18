#include "types.h"

extern s32 mCourseRecordUnit__ClassID_;

extern "C" void mCourseRecordUnit__InitClass(s32 arg0);

extern "C" void mCourseRecordUnit__registerScriptClass(void) {
    mCourseRecordUnit__InitClass(mCourseRecordUnit__ClassID_);
}
