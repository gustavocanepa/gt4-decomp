#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mButton__ClassID_;

extern "C" void mButton__createScriptClass(void) {
    mButton__ClassID_ = adhoc__createClassRecord();
}
