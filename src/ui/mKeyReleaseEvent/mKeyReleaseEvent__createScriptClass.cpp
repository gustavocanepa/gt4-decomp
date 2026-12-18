#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mKeyReleaseEvent__ClassID_;

extern "C" void mKeyReleaseEvent__createScriptClass(void) {
    mKeyReleaseEvent__ClassID_ = adhoc__createClassRecord();
}
