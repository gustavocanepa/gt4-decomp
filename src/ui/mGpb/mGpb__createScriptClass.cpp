#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mGpb__ClassID_;

extern "C" void mGpb__createScriptClass(void) {
    mGpb__ClassID_ = adhoc__createClassRecord();
}
