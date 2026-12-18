#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mColorChipFace__ClassID_;

extern "C" void mColorChipFace__createScriptClass(void) {
    mColorChipFace__ClassID_ = adhoc__createClassRecord();
}
