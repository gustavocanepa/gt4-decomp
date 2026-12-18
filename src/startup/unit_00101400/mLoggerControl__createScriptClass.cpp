#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mLoggerControl__ClassID_;

extern "C" void mLoggerControl__createScriptClass(void) {
    mLoggerControl__ClassID_ = adhoc__createClassRecord();
}
