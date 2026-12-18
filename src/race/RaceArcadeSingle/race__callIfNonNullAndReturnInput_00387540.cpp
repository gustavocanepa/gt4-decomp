#include "types.h"

extern "C" void RaceArcadeSingle__construct();

extern "C" s32 race__callIfNonNullAndReturnInput_00387540(s32 arg0) {
    if (arg0 != 0) {
        RaceArcadeSingle__construct();
    }
    return arg0;
}
