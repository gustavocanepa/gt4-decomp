#include "types.h"

extern s32 mSession__ClassID_;

extern "C" void mSession__registerNatives(s32 arg0);

extern "C" void mSession__registerScriptClass(void) {
    mSession__registerNatives(mSession__ClassID_);
}
