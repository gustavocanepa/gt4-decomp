#include "types.h"

extern s32 mSound__ClassID_;

extern "C" void mSound__InitClass(s32 arg0);

extern "C" void mSound__registerScriptClass(void) {
    mSound__InitClass(mSound__ClassID_);
}
