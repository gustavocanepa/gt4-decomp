#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mScrollArrow__ClassID_;

extern "C" void mScrollArrow__createScriptClass(void) {
    mScrollArrow__ClassID_ = adhoc__createClassRecord();
}
