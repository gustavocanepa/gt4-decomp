#include "types.h"

extern s32 mProject__ClassID_;

extern "C" void mProject__InitClass(s32 arg0);

extern "C" void mProject__registerScriptClass(void) {
    mProject__InitClass(mProject__ClassID_);
}
