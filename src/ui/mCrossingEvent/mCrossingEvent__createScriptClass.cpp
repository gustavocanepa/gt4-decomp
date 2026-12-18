#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mCrossingEvent__ClassID_;

extern "C" void mCrossingEvent__createScriptClass(void) {
    mCrossingEvent__ClassID_ = adhoc__createClassRecord();
}
