#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mRaceRecordUnit__ClassID_;

extern "C" void mRaceRecordUnit__createScriptClass(void) {
    mRaceRecordUnit__ClassID_ = adhoc__createClassRecord();
}
