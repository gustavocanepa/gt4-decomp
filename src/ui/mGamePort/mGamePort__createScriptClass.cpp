#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mGamePort__ClassID_;

extern "C" void mGamePort__createScriptClass(void) {
    mGamePort__ClassID_ = adhoc__createClassRecord();
}
