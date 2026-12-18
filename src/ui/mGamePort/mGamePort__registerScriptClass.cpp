#include "types.h"

extern s32 mGamePort__ClassID_;

extern "C" void mGamePort__InitClass(s32 arg0);

extern "C" void mGamePort__registerScriptClass(void) {
    mGamePort__InitClass(mGamePort__ClassID_);
}
