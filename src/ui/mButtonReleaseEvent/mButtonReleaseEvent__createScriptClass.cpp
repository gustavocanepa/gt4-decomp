#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mButtonReleaseEvent__ClassID_;

extern "C" void mButtonReleaseEvent__createScriptClass(void) {
    mButtonReleaseEvent__ClassID_ = adhoc__createClassRecord();
}
