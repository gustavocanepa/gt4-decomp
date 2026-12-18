#include "types.h"

extern s32 mWatcher__ClassID_;

extern "C" void mWatcher__InitClass(s32 arg0);

extern "C" void mWatcher__registerScriptClass(void) {
    mWatcher__InitClass(mWatcher__ClassID_);
}
