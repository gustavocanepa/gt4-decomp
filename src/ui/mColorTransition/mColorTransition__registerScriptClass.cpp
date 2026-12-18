#include "types.h"

extern s32 mColorTransition__ClassID_;

extern "C" void mColorTransition__registerNatives(s32 arg0);

extern "C" void mColorTransition__registerScriptClass(void) {
    mColorTransition__registerNatives(mColorTransition__ClassID_);
}
