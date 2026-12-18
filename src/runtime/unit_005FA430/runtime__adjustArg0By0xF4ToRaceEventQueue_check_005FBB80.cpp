#include "types.h"

extern "C" s32 RaceEventQueue__check(s32 arg0);

extern "C" s32 runtime__adjustArg0By0xF4ToRaceEventQueue_check_005FBB80(s32 arg0) {
    return RaceEventQueue__check(arg0 + 0xF4);
}
