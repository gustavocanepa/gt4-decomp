#include "types.h"

extern s32 mRaceRecordUnit__ClassID_;

extern "C" void mRaceRecordUnit__InitClass(s32 arg0);

extern "C" void mRaceRecordUnit__registerScriptClass(void) {
    mRaceRecordUnit__InitClass(mRaceRecordUnit__ClassID_);
}
