#include "types.h"

extern s32 mColorWindow__ClassID_;

extern "C" void mColorWindow__registerNatives(s32 arg0);

extern "C" void mColorWindow__registerScriptClass(void) {
    mColorWindow__registerNatives(mColorWindow__ClassID_);
}
