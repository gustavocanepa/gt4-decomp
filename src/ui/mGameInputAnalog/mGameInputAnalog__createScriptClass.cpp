#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mGameInputAnalog__ClassID_;

extern "C" void mGameInputAnalog__createScriptClass(void) {
    mGameInputAnalog__ClassID_ = adhoc__createClassRecord();
}
