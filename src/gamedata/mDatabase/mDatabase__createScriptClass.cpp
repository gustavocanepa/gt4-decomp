#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mDatabase__ClassID_;

extern "C" void mDatabase__createScriptClass(void) {
    mDatabase__ClassID_ = adhoc__createClassRecord();
}
