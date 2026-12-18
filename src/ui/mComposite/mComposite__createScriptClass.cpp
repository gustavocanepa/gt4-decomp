#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mComposite__ClassID_;

extern "C" void mComposite__createScriptClass(void) {
    mComposite__ClassID_ = adhoc__createClassRecord();
}
