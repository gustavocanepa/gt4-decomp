#include "types.h"

extern s32 mDemonstration__ClassID_;

extern "C" void mDemonstration__InitClass(s32 arg0);

extern "C" void mDemonstration__registerScriptClass(void) {
    mDemonstration__InitClass(mDemonstration__ClassID_);
}
