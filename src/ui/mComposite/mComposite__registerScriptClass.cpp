#include "types.h"

extern s32 mComposite__ClassID_;

extern "C" void mComposite__InitClass(s32 arg0);

extern "C" void mComposite__registerScriptClass(void) {
    mComposite__InitClass(mComposite__ClassID_);
}
