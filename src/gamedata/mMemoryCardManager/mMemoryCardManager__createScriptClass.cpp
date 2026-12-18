#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mMemoryCardManager__ClassID_;

extern "C" void mMemoryCardManager__createScriptClass(void) {
    mMemoryCardManager__ClassID_ = adhoc__createClassRecord();
}
