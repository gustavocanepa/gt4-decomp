#include "types.h"

extern s32 hClass__ClassID_;

extern "C" void hClass__registerNatives(s32 arg0);

extern "C" void hClass__registerScriptClass(void) {
    hClass__registerNatives(hClass__ClassID_);
}
