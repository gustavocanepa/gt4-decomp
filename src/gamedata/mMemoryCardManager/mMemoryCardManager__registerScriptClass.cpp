#include "types.h"

extern s32 mMemoryCardManager__ClassID_;

extern "C" void mMemoryCardManager__registerNatives(s32 arg0);

extern "C" void mMemoryCardManager__registerScriptClass(void) {
    mMemoryCardManager__registerNatives(mMemoryCardManager__ClassID_);
}
