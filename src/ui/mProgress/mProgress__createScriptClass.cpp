#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mProgress__ClassID_;

extern "C" void mProgress__createScriptClass(void) {
    mProgress__ClassID_ = adhoc__createClassRecord();
}
