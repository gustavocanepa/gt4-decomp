#include "types.h"

extern "C" void AutomobileControlRecord__Manager__reset(s32 arg0);

extern "C" void runtime__adjustArg0By0xD4ToAutomobileControlRecord_Manager_reset(s32 arg0) {
    AutomobileControlRecord__Manager__reset(arg0 + 0xD4);
}
