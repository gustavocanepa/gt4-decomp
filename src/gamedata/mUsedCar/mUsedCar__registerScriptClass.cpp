#include "types.h"

extern s32 mUsedCar__ClassID_;

extern "C" void mUsedCar__registerNatives(s32 arg0);

extern "C" void mUsedCar__registerScriptClass(void) {
    mUsedCar__registerNatives(mUsedCar__ClassID_);
}
