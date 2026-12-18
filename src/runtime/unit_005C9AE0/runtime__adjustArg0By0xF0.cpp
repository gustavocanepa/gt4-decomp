#include "types.h"

extern "C" s32 func_00220A08(s32 arg0);

extern "C" s32 runtime__adjustArg0By0xF0(s32 arg0) {
    return func_00220A08(arg0 + 0xF0);
}
