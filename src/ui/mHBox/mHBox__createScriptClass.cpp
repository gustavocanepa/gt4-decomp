#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mHBox__ClassID_;

extern "C" void mHBox__createScriptClass(void) {
    mHBox__ClassID_ = adhoc__createClassRecord();
}
