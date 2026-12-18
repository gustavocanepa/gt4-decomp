#include "types.h"

extern s32 mColorObject__ClassID_;

extern "C" void mColorObject__InitClass(s32 arg0);

extern "C" void mColorObject__registerScriptClass(void) {
    mColorObject__InitClass(mColorObject__ClassID_);
}
