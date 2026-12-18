#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mStorage__ClassID_;

extern "C" void mStorage__createScriptClass(void) {
    mStorage__ClassID_ = adhoc__createClassRecord();
}
