#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mButtonPressEvent__ClassID_;

extern "C" void mButtonPressEvent__createScriptClass(void) {
    mButtonPressEvent__ClassID_ = adhoc__createClassRecord();
}
