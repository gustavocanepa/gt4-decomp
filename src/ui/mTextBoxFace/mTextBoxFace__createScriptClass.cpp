#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mTextBoxFace__ClassID_;

extern "C" void mTextBoxFace__createScriptClass(void) {
    mTextBoxFace__ClassID_ = adhoc__createClassRecord();
}
