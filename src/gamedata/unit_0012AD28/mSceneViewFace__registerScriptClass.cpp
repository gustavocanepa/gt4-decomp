#include "types.h"

extern s32 mSceneViewFace__ClassID_;

extern "C" void mSceneViewFace__registerNatives(s32 arg0);

extern "C" void mSceneViewFace__registerScriptClass(void) {
    mSceneViewFace__registerNatives(mSceneViewFace__ClassID_);
}
