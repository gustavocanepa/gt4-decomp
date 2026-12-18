#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mSound__ClassID_;

extern "C" void mSound__createScriptClass(void) {
    mSound__ClassID_ = adhoc__createClassRecord();
}
