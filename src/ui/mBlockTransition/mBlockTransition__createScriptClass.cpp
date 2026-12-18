#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mBlockTransition__ClassID_;

extern "C" void mBlockTransition__createScriptClass(void) {
    mBlockTransition__ClassID_ = adhoc__createClassRecord();
}
