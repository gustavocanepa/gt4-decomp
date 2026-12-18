#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mToolTipFace__ClassID_;

extern "C" void mToolTipFace__createScriptClass(void) {
    mToolTipFace__ClassID_ = adhoc__createClassRecord();
}
