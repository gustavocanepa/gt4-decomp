#include "types.h"

extern s32 mCalendar__ClassID_;

extern "C" void mCalendar__registerNatives(s32 arg0);

extern "C" void mCalendar__registerScriptClass(void) {
    mCalendar__registerNatives(mCalendar__ClassID_);
}
