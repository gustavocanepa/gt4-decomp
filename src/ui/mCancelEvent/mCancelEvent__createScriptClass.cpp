#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mCancelEvent__ClassID_;

extern "C" void mCancelEvent__createScriptClass(void) {
    mCancelEvent__ClassID_ = adhoc__createClassRecord();
}
