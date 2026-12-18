#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mEyetoyFace__ClassID_;

extern "C" void mEyetoyFace__createScriptClass(void) {
    mEyetoyFace__ClassID_ = adhoc__createClassRecord();
}
