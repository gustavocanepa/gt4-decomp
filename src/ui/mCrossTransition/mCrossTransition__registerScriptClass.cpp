#include "types.h"

extern s32 mCrossTransition__ClassID_;

extern "C" void mCrossTransition__InitClass(s32 arg0);

extern "C" void mCrossTransition__registerScriptClass(void) {
    mCrossTransition__InitClass(mCrossTransition__ClassID_);
}
