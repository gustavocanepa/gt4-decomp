#include "types.h"

extern s32 mGameInputAnalog__ClassID_;

extern "C" void mGameInputAnalog__InitClass(s32 arg0);

extern "C" void mGameInputAnalog__registerScriptClass(void) {
    mGameInputAnalog__InitClass(mGameInputAnalog__ClassID_);
}
