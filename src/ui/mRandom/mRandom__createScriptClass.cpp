#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mRandom__ClassID_;

extern "C" void mRandom__createScriptClass(void) {
    mRandom__ClassID_ = adhoc__createClassRecord();
}
