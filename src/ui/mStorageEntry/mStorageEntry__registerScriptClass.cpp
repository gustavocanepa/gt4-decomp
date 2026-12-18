#include "types.h"

extern s32 mStorageEntry__ClassID_;

extern "C" void mStorageEntry__InitClass(s32 arg0);

extern "C" void mStorageEntry__registerScriptClass(void) {
    mStorageEntry__InitClass(mStorageEntry__ClassID_);
}
