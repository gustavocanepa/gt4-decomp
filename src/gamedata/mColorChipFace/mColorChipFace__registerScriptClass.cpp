#include "types.h"

extern s32 mColorChipFace__ClassID_;

extern "C" void mColorChipFace__InitClass(s32 arg0);

extern "C" void mColorChipFace__registerScriptClass(void) {
    mColorChipFace__InitClass(mColorChipFace__ClassID_);
}
