#include "types.h"

extern s32 mUpdateContext__ClassID_;

extern "C" void mUpdateContext__registerNatives(s32 arg0);

extern "C" void mUpdateContext__registerScriptClass(void) {
    mUpdateContext__registerNatives(mUpdateContext__ClassID_);
}
