#include "types.h"

extern s32 mMemoryCardFile__ClassID_;

extern "C" void mMemoryCardFile__registerNatives(s32 arg0);

extern "C" void mMemoryCardFile__registerScriptClass(void) {
    mMemoryCardFile__registerNatives(mMemoryCardFile__ClassID_);
}
