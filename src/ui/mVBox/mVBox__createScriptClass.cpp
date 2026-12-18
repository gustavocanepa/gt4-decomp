#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mVBox__ClassID_;

extern "C" void mVBox__createScriptClass(void) {
    mVBox__ClassID_ = adhoc__createClassRecord();
}
