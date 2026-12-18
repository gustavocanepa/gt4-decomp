#include "types.h"

extern s32 hCode__ClassID_;

extern "C" void hCode__registerNatives(s32 arg0);

extern "C" void hCode__registerScriptClass(void) {
    hCode__registerNatives(hCode__ClassID_);
}
