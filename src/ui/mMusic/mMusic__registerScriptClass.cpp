#include "types.h"

extern s32 mMusic__ClassID_;

extern "C" void mMusic__InitClass(s32 arg0);

extern "C" void mMusic__registerScriptClass(void) {
    mMusic__InitClass(mMusic__ClassID_);
}
