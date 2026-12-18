#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mMemoryCardFile__ClassID_;

extern "C" void mMemoryCardFile__createScriptClass(void) {
    mMemoryCardFile__ClassID_ = adhoc__createClassRecord();
}
