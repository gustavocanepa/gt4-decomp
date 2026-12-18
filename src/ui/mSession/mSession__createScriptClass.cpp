#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mSession__ClassID_;

extern "C" void mSession__createScriptClass(void) {
    mSession__ClassID_ = adhoc__createClassRecord();
}
