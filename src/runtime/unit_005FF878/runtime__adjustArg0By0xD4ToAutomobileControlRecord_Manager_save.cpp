#include "types.h"

extern "C" void AutomobileControlRecord__Manager__save(s32 arg0);

extern "C" void runtime__adjustArg0By0xD4ToAutomobileControlRecord_Manager_save(s32 arg0) {
    AutomobileControlRecord__Manager__save(arg0 + 0xD4);
}
