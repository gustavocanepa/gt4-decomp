#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mScrollable__ClassID_;

extern "C" void mScrollable__createScriptClass(void) {
    mScrollable__ClassID_ = adhoc__createClassRecord();
}
