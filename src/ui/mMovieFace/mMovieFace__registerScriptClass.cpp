#include "types.h"

extern s32 mMovieFace__ClassID_;

extern "C" void mMovieFace__registerNatives(s32 arg0);

extern "C" void mMovieFace__registerScriptClass(void) {
    mMovieFace__registerNatives(mMovieFace__ClassID_);
}
