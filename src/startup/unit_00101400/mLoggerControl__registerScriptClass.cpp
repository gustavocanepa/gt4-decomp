#include "types.h"

extern s32 mLoggerControl__ClassID_;

extern "C" void mLoggerControl__registerNatives(s32 arg0);

extern "C" void mLoggerControl__registerScriptClass(void) {
    mLoggerControl__registerNatives(mLoggerControl__ClassID_);
}
