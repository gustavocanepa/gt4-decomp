#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mFBox__ClassID_;

extern "C" void mFBox__createScriptClass(void) {
    mFBox__ClassID_ = adhoc__createClassRecord();
}
