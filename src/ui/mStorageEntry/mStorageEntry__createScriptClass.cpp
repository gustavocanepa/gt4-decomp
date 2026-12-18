#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mStorageEntry__ClassID_;

extern "C" void mStorageEntry__createScriptClass(void) {
    mStorageEntry__ClassID_ = adhoc__createClassRecord();
}
