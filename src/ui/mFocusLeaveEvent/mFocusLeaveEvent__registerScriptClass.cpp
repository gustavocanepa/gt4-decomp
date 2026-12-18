#include "types.h"

extern s32 mFocusLeaveEvent__ClassID_;

extern "C" void mFocusLeaveEvent__registerNatives(s32 arg0);

extern "C" void mFocusLeaveEvent__registerScriptClass(void) {
    mFocusLeaveEvent__registerNatives(mFocusLeaveEvent__ClassID_);
}
