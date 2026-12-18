#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mDBox__ClassID_;

extern "C" void mDBox__createScriptClass(void) {
    mDBox__ClassID_ = adhoc__createClassRecord();
}
