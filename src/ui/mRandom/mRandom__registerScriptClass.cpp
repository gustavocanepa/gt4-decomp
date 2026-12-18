#include "types.h"

extern s32 mRandom__ClassID_;

extern "C" void mRandom__InitClass(s32 arg0);

extern "C" void mRandom__registerScriptClass(void) {
    mRandom__InitClass(mRandom__ClassID_);
}
