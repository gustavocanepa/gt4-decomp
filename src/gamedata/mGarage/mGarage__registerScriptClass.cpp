#include "types.h"

extern s32 mGarage__ClassID_;

extern "C" void mGarage__InitClass(s32 arg0);

extern "C" void mGarage__registerScriptClass(void) {
    mGarage__InitClass(mGarage__ClassID_);
}
