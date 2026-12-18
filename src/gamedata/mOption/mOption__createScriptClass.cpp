#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mOption__ClassID_;

extern "C" void mOption__createScriptClass(void) {
    mOption__ClassID_ = adhoc__createClassRecord();
}
