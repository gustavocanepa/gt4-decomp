#include "types.h"

extern s32 mMemoryCardPlayList__ClassID_;

extern "C" void mMemoryCardPlayList__InitClass(s32 arg0);

extern "C" void mMemoryCardPlayList__registerScriptClass(void) {
    mMemoryCardPlayList__InitClass(mMemoryCardPlayList__ClassID_);
}
