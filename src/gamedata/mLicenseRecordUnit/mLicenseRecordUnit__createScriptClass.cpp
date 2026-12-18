#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mLicenseRecordUnit__ClassID_;

extern "C" void mLicenseRecordUnit__createScriptClass(void) {
    mLicenseRecordUnit__ClassID_ = adhoc__createClassRecord();
}
