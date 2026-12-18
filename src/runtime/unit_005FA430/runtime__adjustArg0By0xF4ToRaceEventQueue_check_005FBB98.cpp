#include "types.h"

extern "C" void RaceEventQueue__check(s32 arg0);

extern "C" void runtime__adjustArg0By0xF4ToRaceEventQueue_check_005FBB98(s32 arg0) {
    RaceEventQueue__check(arg0 + 0xF4);
}
