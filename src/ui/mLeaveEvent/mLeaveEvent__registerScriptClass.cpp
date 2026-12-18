#include "types.h"

extern s32 mLeaveEvent__ClassID_;

extern "C" void mLeaveEvent__registerNatives(s32 arg0);

extern "C" void mLeaveEvent__registerScriptClass(void) {
    mLeaveEvent__registerNatives(mLeaveEvent__ClassID_);
}
