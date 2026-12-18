#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mScriptWatcher__ClassID_;

extern "C" void mScriptWatcher__createScriptClass(void) {
    mScriptWatcher__ClassID_ = adhoc__createClassRecord();
}
