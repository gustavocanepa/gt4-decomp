#include "types.h"

extern s32 mProgress__ClassID_;

extern "C" void mProgress__registerNatives(s32 arg0);

extern "C" void mProgress__registerScriptClass(void) {
    mProgress__registerNatives(mProgress__ClassID_);
}
