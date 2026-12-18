#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mProgressFace__ClassID_;

extern "C" void mProgressFace__createScriptClass(void) {
    mProgressFace__ClassID_ = adhoc__createClassRecord();
}
