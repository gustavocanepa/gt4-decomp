#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mVirtualFace__ClassID_;

extern "C" void mVirtualFace__createScriptClass(void) {
    mVirtualFace__ClassID_ = adhoc__createClassRecord();
}
