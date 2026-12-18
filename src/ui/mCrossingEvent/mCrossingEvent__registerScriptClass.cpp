#include "types.h"

extern s32 mCrossingEvent__ClassID_;

extern "C" void mCrossingEvent__registerNatives(s32 arg0);

extern "C" void mCrossingEvent__registerScriptClass(void) {
    mCrossingEvent__registerNatives(mCrossingEvent__ClassID_);
}
