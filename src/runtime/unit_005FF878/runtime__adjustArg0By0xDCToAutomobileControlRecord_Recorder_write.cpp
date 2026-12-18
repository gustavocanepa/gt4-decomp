#include "types.h"

extern "C" void AutomobileControlRecord__Recorder__write(s32 arg0);

extern "C" void runtime__adjustArg0By0xDCToAutomobileControlRecord_Recorder_write(s32 arg0) {
    AutomobileControlRecord__Recorder__write(arg0 + 0xDC);
}
