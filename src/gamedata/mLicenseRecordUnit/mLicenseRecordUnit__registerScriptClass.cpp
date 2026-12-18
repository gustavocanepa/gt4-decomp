#include "types.h"

extern s32 mLicenseRecordUnit__ClassID_;

extern "C" void mLicenseRecordUnit__InitClass(s32 arg0);

extern "C" void mLicenseRecordUnit__registerScriptClass(void) {
    mLicenseRecordUnit__InitClass(mLicenseRecordUnit__ClassID_);
}
