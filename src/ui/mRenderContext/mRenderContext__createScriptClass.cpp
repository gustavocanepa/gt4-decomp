#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mRenderContext__ClassID_;

extern "C" void mRenderContext__createScriptClass(void) {
    mRenderContext__ClassID_ = adhoc__createClassRecord();
}
