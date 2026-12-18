#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mDemonstration__ClassID_;

extern "C" void mDemonstration__createScriptClass(void) {
    mDemonstration__ClassID_ = adhoc__createClassRecord();
}
