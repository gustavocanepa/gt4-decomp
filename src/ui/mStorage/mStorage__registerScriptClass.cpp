#include "types.h"

extern s32 mStorage__ClassID_;

extern "C" void mStorage__InitClass(s32 arg0);

extern "C" void mStorage__registerScriptClass(void) {
    mStorage__InitClass(mStorage__ClassID_);
}
