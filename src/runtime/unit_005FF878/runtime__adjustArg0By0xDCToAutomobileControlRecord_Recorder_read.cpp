#include "types.h"

extern "C" void AutomobileControlRecord__Recorder__read(s32 arg0);

extern "C" void runtime__adjustArg0By0xDCToAutomobileControlRecord_Recorder_read(s32 arg0) {
    AutomobileControlRecord__Recorder__read(arg0 + 0xDC);
}
