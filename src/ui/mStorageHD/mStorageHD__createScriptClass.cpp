#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mStorageHD__ClassID_;

extern "C" void mStorageHD__createScriptClass(void) {
    mStorageHD__ClassID_ = adhoc__createClassRecord();
}
