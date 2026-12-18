#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mTransform__ClassID_;

extern "C" void mTransform__createScriptClass(void) {
    mTransform__ClassID_ = adhoc__createClassRecord();
}
