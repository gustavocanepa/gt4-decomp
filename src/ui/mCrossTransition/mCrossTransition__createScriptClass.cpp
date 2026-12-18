#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mCrossTransition__ClassID_;

extern "C" void mCrossTransition__createScriptClass(void) {
    mCrossTransition__ClassID_ = adhoc__createClassRecord();
}
