#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mScrollPinch__ClassID_;

extern "C" void mScrollPinch__createScriptClass(void) {
    mScrollPinch__ClassID_ = adhoc__createClassRecord();
}
