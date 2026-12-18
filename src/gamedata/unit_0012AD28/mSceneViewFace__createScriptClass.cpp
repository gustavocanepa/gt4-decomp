#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mSceneViewFace__ClassID_;

extern "C" void mSceneViewFace__createScriptClass(void) {
    mSceneViewFace__ClassID_ = adhoc__createClassRecord();
}
