#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mMusic__ClassID_;

extern "C" void mMusic__createScriptClass(void) {
    mMusic__ClassID_ = adhoc__createClassRecord();
}
