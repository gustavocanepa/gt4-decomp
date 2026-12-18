#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mUsedCar__ClassID_;

extern "C" void mUsedCar__createScriptClass(void) {
    mUsedCar__ClassID_ = adhoc__createClassRecord();
}
