#include "types.h"

extern s32 mSystem__ClassID_;

extern "C" void mSystem__InitClass(s32 arg0);

extern "C" void mSystem__registerScriptClass(void) {
    mSystem__InitClass(mSystem__ClassID_);
}
