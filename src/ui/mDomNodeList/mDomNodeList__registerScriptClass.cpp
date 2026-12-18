#include "types.h"

extern s32 mDomNodeList__ClassID_;

extern "C" void mDomNodeList__registerNatives(s32 arg0);

extern "C" void mDomNodeList__registerScriptClass(void) {
    mDomNodeList__registerNatives(mDomNodeList__ClassID_);
}
