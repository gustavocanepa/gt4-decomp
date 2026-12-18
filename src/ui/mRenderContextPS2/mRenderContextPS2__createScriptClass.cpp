#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mRenderContextPS3__ClassID_;

extern "C" void mRenderContextPS2__createScriptClass(void) {
    mRenderContextPS3__ClassID_ = adhoc__createClassRecord();
}
