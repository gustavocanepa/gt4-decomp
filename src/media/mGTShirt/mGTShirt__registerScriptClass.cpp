#include "types.h"

extern s32 mGTShirt__ClassID_;

extern "C" void mGTShirt__InitClass(s32 arg0);

extern "C" void mGTShirt__registerScriptClass(void) {
    mGTShirt__InitClass(mGTShirt__ClassID_);
}
