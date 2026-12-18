#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mStream__ClassID_;

extern "C" void mStream__createScriptClass(void) {
    mStream__ClassID_ = adhoc__createClassRecord();
}
