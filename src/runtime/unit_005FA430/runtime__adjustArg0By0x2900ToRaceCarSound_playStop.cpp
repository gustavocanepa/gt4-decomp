#include "types.h"

extern "C" void RaceCarSound__playStop(void *arg0, s32 arg1);

extern "C" void runtime__adjustArg0By0x2900ToRaceCarSound_playStop(char *arg0) {
    RaceCarSound__playStop(arg0 + 0x2900, 1);
}
