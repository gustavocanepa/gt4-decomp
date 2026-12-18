#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mCourseRecordUnit__ClassID_;

extern "C" void mCourseRecordUnit__createScriptClass(void) {
    mCourseRecordUnit__ClassID_ = adhoc__createClassRecord();
}
