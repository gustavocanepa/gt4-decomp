#include "types.h"

extern "C" void AutomobileControlRecord__Recorder__finish(s32 arg0);

extern "C" void runtime__adjustArg0By0xDCToAutomobileControlRecord_Recorder_finish(s32 arg0) {
    AutomobileControlRecord__Recorder__finish(arg0 + 0xDC);
}
