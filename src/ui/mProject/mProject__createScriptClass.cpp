#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mProject__ClassID_;

extern "C" void mProject__createScriptClass(void) {
    mProject__ClassID_ = adhoc__createClassRecord();
}
