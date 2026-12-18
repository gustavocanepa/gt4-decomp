#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mKeyboardBox__ClassID_;

extern "C" void mKeyboardBox__createScriptClass(void) {
    mKeyboardBox__ClassID_ = adhoc__createClassRecord();
}
