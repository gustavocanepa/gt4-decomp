#include "types.h"

extern s32 mStream__ClassID_;

extern "C" void mStream__InitClass(s32 arg0);

extern "C" void mStream__registerScriptClass(void) {
    mStream__InitClass(mStream__ClassID_);
}
