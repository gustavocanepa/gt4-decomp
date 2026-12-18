#include "types.h"

extern "C" s32 func_00346A28(s32 arg0);

extern "C" s32 runtime__adjustArg0By0xD4(s32 arg0) {
    return func_00346A28(arg0 + 0xD4);
}
