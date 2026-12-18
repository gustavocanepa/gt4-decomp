#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mMotionEvent__ClassID_;

extern "C" void mMotionEvent__createScriptClass(void) {
    mMotionEvent__ClassID_ = adhoc__createClassRecord();
}
