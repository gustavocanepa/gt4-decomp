#include "types.h"

extern s32 mGameInputButton__ClassID_;

extern "C" void mGameInputButton__InitClass(s32 arg0);

extern "C" void mGameInputButton__registerScriptClass(void) {
    mGameInputButton__InitClass(mGameInputButton__ClassID_);
}
