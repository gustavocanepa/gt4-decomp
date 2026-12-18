#include "types.h"

extern "C" s32 func_004454D0(s32 arg0);

extern "C" s32 runtime__adjustArg0By0x20_005FAD10(s32 arg0) {
    return func_004454D0(arg0 + 0x20);
}
