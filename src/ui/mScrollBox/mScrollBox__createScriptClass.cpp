#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mScrollBox__ClassID_;

extern "C" void mScrollBox__createScriptClass(void) {
    mScrollBox__ClassID_ = adhoc__createClassRecord();
}
