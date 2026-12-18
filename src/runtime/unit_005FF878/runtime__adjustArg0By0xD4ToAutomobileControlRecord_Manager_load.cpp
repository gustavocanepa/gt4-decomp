#include "types.h"

extern "C" s32 AutomobileControlRecord__Manager__load(s32 arg0);

extern "C" s32 runtime__adjustArg0By0xD4ToAutomobileControlRecord_Manager_load(s32 arg0) {
    return AutomobileControlRecord__Manager__load(arg0 + 0xD4);
}
