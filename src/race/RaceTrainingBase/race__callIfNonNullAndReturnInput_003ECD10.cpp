#include "types.h"

extern "C" void RaceTrainingBase__structor_0();

extern "C" s32 race__callIfNonNullAndReturnInput_003ECD10(s32 arg0) {
    if (arg0 != 0) {
        RaceTrainingBase__structor_0();
    }
    return arg0;
}
