#include "types.h"

extern s32 mScrollPinch__ClassID_;

extern "C" void mScrollPinch__registerNatives(s32 arg0);

extern "C" void mScrollPinch__registerScriptClass(void) {
    mScrollPinch__registerNatives(mScrollPinch__ClassID_);
}
