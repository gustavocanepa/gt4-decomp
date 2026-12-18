#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mManager__ClassID_;

extern "C" void mManager__createScriptClass(void) {
    mManager__ClassID_ = adhoc__createClassRecord();
}
