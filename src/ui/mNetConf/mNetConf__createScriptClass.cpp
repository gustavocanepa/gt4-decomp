#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mNetConf__ClassID_;

extern "C" void mNetConf__createScriptClass(void) {
    mNetConf__ClassID_ = adhoc__createClassRecord();
}
