#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mWatcher__ClassID_;

extern "C" void mWatcher__createScriptClass(void) {
    mWatcher__ClassID_ = adhoc__createClassRecord();
}
