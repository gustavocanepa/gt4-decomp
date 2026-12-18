#include "types.h"

extern "C" s32 AutomobileControlRecord__Manager__size(s32 arg0);

extern "C" s32 runtime__adjustArg0By0xD4ToAutomobileControlRecord_Manager_size(s32 arg0) {
    return AutomobileControlRecord__Manager__size(arg0 + 0xD4);
}
