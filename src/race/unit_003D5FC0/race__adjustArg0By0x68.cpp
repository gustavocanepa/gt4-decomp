#include "types.h"

extern "C" s32 func_00578598(s32 arg0);

extern "C" s32 race__adjustArg0By0x68(s32 arg0) {
    return func_00578598(arg0 + 0x68);
}
