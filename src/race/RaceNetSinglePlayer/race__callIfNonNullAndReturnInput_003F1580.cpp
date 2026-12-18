#include "types.h"

extern "C" void RaceNetSinglePlayer__construct();

extern "C" s32 race__callIfNonNullAndReturnInput_003F1580(s32 arg0) {
    if (arg0 != 0) {
        RaceNetSinglePlayer__construct();
    }
    return arg0;
}
