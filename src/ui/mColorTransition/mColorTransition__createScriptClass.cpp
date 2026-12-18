#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mColorTransition__ClassID_;

extern "C" void mColorTransition__createScriptClass(void) {
    mColorTransition__ClassID_ = adhoc__createClassRecord();
}
