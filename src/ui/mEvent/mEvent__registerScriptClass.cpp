#include "types.h"

extern s32 mEvent__ClassID_;

extern "C" void mEvent__InitClass(s32 arg0);

extern "C" void mEvent__registerScriptClass(void) {
    mEvent__InitClass(mEvent__ClassID_);
}
