#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mTransition__ClassID_;

extern "C" void mTransition__createScriptClass(void) {
    mTransition__ClassID_ = adhoc__createClassRecord();
}
