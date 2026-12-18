#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mCarGarage__ClassID_;

extern "C" void mCarGarage__createScriptClass(void) {
    mCarGarage__ClassID_ = adhoc__createClassRecord();
}
