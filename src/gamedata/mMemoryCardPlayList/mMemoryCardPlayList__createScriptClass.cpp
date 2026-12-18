#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mMemoryCardPlayList__ClassID_;

extern "C" void mMemoryCardPlayList__createScriptClass(void) {
    mMemoryCardPlayList__ClassID_ = adhoc__createClassRecord();
}
