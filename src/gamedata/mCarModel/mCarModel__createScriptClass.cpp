#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mCarModel__ClassID_;

extern "C" void mCarModel__createScriptClass(void) {
    mCarModel__ClassID_ = adhoc__createClassRecord();
}
