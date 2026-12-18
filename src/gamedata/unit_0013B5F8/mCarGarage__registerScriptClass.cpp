#include "types.h"

extern s32 mCarGarage__ClassID_;

extern "C" void mCarGarage__registerNatives(s32 arg0);

extern "C" void mCarGarage__registerScriptClass(void) {
    mCarGarage__registerNatives(mCarGarage__ClassID_);
}
