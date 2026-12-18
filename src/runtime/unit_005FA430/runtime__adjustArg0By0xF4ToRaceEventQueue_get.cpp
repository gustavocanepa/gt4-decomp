#include "types.h"

extern "C" void RaceEventQueue__get(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

extern "C" void runtime__adjustArg0By0xF4ToRaceEventQueue_get(s32 arg0, s32 arg1, s32 arg2) {
    RaceEventQueue__get(arg0 + 0xF4, arg1, arg2, 1);
}
