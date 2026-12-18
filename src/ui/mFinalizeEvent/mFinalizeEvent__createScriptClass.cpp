#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mFinalizeEvent__ClassID_;

extern "C" void mFinalizeEvent__createScriptClass(void) {
    mFinalizeEvent__ClassID_ = adhoc__createClassRecord();
}
