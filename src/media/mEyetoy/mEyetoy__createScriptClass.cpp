#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mEyetoy__ClassID_;

extern "C" void mEyetoy__createScriptClass(void) {
    mEyetoy__ClassID_ = adhoc__createClassRecord();
}
