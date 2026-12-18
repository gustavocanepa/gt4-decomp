#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mUpdateContext__ClassID_;

extern "C" void mUpdateContext__createScriptClass(void) {
    mUpdateContext__ClassID_ = adhoc__createClassRecord();
}
