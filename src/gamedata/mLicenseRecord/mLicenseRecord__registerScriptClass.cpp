#include "types.h"

extern s32 mLicenseRecord__ClassID_;

extern "C" void mLicenseRecord__registerNatives(s32 arg0);

extern "C" void mLicenseRecord__registerScriptClass(void) {
    mLicenseRecord__registerNatives(mLicenseRecord__ClassID_);
}
