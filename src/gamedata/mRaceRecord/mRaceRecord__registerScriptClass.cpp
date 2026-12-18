#include "types.h"

extern s32 mRaceRecord__ClassID_;

extern "C" void mRaceRecord__InitClass(s32 arg0);

extern "C" void mRaceRecord__registerScriptClass(void) {
    mRaceRecord__InitClass(mRaceRecord__ClassID_);
}
