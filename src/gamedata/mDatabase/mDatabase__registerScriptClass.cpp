#include "types.h"

extern s32 mDatabase__ClassID_;

extern "C" void mDatabase__InitClass(s32 arg0);

extern "C" void mDatabase__registerScriptClass(void) {
    mDatabase__InitClass(mDatabase__ClassID_);
}
