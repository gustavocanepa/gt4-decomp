#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mColorObject__ClassID_;

extern "C" void mColorObject__createScriptClass(void) {
    mColorObject__ClassID_ = adhoc__createClassRecord();
}
