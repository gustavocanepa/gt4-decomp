#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mFlashFace__ClassID_;

extern "C" void mFlashFace__createScriptClass(void) {
    mFlashFace__ClassID_ = adhoc__createClassRecord();
}
