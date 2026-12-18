#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mShell__ClassID_;

extern "C" void mShell__createScriptClass(void) {
    mShell__ClassID_ = adhoc__createClassRecord();
}
