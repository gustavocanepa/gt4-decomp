#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mScrollBase__ClassID_;

extern "C" void mScrollBase__createScriptClass(void) {
    mScrollBase__ClassID_ = adhoc__createClassRecord();
}
