#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mMBox__ClassID_;

extern "C" void mMBox__createScriptClass(void) {
    mMBox__ClassID_ = adhoc__createClassRecord();
}
