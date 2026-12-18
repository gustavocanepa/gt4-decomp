#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mActivateEvent__ClassID_;

extern "C" void mActivateEvent__createScriptClass(void) {
    mActivateEvent__ClassID_ = adhoc__createClassRecord();
}
