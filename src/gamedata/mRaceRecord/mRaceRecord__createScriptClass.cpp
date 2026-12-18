#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mRaceRecord__ClassID_;

extern "C" void mRaceRecord__createScriptClass(void) {
    mRaceRecord__ClassID_ = adhoc__createClassRecord();
}
