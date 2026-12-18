#include "types.h"

extern s32 mCarModel__ClassID_;

extern "C" void mCarModel__InitClass(s32 arg0);

extern "C" void mCarModel__registerScriptClass(void) {
    mCarModel__InitClass(mCarModel__ClassID_);
}
