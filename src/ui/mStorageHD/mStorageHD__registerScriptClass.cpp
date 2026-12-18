#include "types.h"

extern s32 mStorageHD__ClassID_;

extern "C" void mStorageHD__registerNatives(s32 arg0);

extern "C" void mStorageHD__registerScriptClass(void) {
    mStorageHD__registerNatives(mStorageHD__ClassID_);
}
