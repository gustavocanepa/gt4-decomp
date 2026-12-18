#include "types.h"

extern "C" void RaceBasic__structor_0();

extern "C" s32 race__callIfNonNullAndReturnInput_0038A630(s32 arg0) {
    if (arg0 != 0) {
        RaceBasic__structor_0();
    }
    return arg0;
}
