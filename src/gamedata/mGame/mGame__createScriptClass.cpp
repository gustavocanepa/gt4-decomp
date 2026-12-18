#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mGame__ClassID_;

extern "C" void mGame__createScriptClass(void) {
    mGame__ClassID_ = adhoc__createClassRecord();
}
