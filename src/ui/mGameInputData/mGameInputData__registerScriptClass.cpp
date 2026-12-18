#include "types.h"

extern s32 mGameInputData__ClassID_;

extern "C" void mGameInputData__registerNatives(s32 arg0);

extern "C" void mGameInputData__registerScriptClass(void) {
    mGameInputData__registerNatives(mGameInputData__ClassID_);
}
