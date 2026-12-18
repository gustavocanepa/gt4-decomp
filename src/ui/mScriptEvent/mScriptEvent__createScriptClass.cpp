#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mScriptEvent__ClassID_;

extern "C" void mScriptEvent__createScriptClass(void) {
    mScriptEvent__ClassID_ = adhoc__createClassRecord();
}
