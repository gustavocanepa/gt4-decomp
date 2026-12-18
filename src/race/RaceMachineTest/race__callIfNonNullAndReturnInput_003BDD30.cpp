#include "types.h"

extern "C" void RaceMachineTest__structor_0();

extern "C" s32 race__callIfNonNullAndReturnInput_003BDD30(s32 arg0) {
    if (arg0 != 0) {
        RaceMachineTest__structor_0();
    }
    return arg0;
}
