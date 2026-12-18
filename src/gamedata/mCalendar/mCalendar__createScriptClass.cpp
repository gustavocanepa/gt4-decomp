#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mCalendar__ClassID_;

extern "C" void mCalendar__createScriptClass(void) {
    mCalendar__ClassID_ = adhoc__createClassRecord();
}
