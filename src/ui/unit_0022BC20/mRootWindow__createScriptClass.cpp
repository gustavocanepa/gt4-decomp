#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mRootWindow__ClassID_;

extern "C" void mRootWindow__createScriptClass(void) {
    mRootWindow__ClassID_ = adhoc__createClassRecord();
}
