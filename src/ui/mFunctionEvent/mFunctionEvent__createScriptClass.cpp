#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mFunctionEvent__ClassID_;

extern "C" void mFunctionEvent__createScriptClass(void) {
    mFunctionEvent__ClassID_ = adhoc__createClassRecord();
}
