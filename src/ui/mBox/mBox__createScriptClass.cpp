#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mBox__ClassID_;

extern "C" void mBox__createScriptClass(void) {
    mBox__ClassID_ = adhoc__createClassRecord();
}
