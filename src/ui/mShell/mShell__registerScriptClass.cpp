#include "types.h"

extern s32 mShell__ClassID_;

extern "C" void mShell__InitClass(s32 arg0);

extern "C" void mShell__registerScriptClass(void) {
    mShell__InitClass(mShell__ClassID_);
}
