#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mKeyPressEvent__ClassID_;

extern "C" void mKeyPressEvent__createScriptClass(void) {
    mKeyPressEvent__ClassID_ = adhoc__createClassRecord();
}
