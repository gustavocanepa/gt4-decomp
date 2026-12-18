#include "types.h"

extern s32 mScriptWatcher__ClassID_;

extern "C" void mScriptWatcher__registerNatives(s32 arg0);

extern "C" void mScriptWatcher__registerScriptClass(void) {
    mScriptWatcher__registerNatives(mScriptWatcher__ClassID_);
}
