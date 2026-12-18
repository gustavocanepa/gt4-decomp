#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mEvent__ClassID_;

extern "C" void mEvent__createScriptClass(void) {
    mEvent__ClassID_ = adhoc__createClassRecord();
}
