#include "types.h"

extern s32 RaceInformation__random;

extern "C" void race__writeWordAtRaceInformation__random(s32 arg0) {
    RaceInformation__random = arg0;
}
