#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mPipe__ClassID_;

extern "C" void mPipe__createScriptClass(void) {
    mPipe__ClassID_ = adhoc__createClassRecord();
}
