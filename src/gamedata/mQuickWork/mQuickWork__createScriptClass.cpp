#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mQuickWork__ClassID_;

extern "C" void mQuickWork__createScriptClass(void) {
    mQuickWork__ClassID_ = adhoc__createClassRecord();
}
