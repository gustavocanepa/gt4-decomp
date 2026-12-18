#include "types.h"

extern s32 mNetConf__ClassID_;

extern "C" void mNetConf__registerNatives(s32 arg0);

extern "C" void mNetConf__registerScriptClass(void) {
    mNetConf__registerNatives(mNetConf__ClassID_);
}
