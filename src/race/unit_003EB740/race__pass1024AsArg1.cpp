#include "types.h"

extern "C" s32 func_00480DB8(s32 arg0, s32 arg1);

extern "C" s32 race__pass1024AsArg1(s32 arg0) {
    return func_00480DB8(arg0, 0x400);
}
