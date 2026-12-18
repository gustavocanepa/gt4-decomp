#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mFocusLeaveEvent__ClassID_;

extern "C" void mFocusLeaveEvent__createScriptClass(void) {
    mFocusLeaveEvent__ClassID_ = adhoc__createClassRecord();
}
