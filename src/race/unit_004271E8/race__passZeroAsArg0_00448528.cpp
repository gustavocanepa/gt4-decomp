#include "types.h"

extern "C" s32 func_00448420(s32 arg0);

extern "C" s32 race__passZeroAsArg0_00448528(void) {
    s32 a = 0;
    return func_00448420(a);
}
