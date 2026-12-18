#include "types.h"

extern s32 mUpdateContextPS3__ClassID_;

extern "C" void mUpdateContextPS2__registerNatives(s32 arg0);

extern "C" void mUpdateContextPS2__registerScriptClass(void) {
    mUpdateContextPS2__registerNatives(mUpdateContextPS3__ClassID_);
}
