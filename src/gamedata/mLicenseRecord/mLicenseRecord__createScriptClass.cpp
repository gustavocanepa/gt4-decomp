#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mLicenseRecord__ClassID_;

extern "C" void mLicenseRecord__createScriptClass(void) {
    mLicenseRecord__ClassID_ = adhoc__createClassRecord();
}
