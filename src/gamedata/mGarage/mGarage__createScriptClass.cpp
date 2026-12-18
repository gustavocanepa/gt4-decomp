#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mGarage__ClassID_;

extern "C" void mGarage__createScriptClass(void) {
    mGarage__ClassID_ = adhoc__createClassRecord();
}
