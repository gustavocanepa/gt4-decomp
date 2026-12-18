#include "types.h"

extern s32 mMotionEvent__ClassID_;

extern "C" void mMotionEvent__registerNatives(s32 arg0);

extern "C" void mMotionEvent__registerScriptClass(void) {
    mMotionEvent__registerNatives(mMotionEvent__ClassID_);
}
