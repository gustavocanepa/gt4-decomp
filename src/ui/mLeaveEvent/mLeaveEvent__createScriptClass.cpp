#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mLeaveEvent__ClassID_;

extern "C" void mLeaveEvent__createScriptClass(void) {
    mLeaveEvent__ClassID_ = adhoc__createClassRecord();
}
