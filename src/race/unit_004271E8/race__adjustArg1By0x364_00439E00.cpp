#include "types.h"

extern "C" s32 func_00439D70(s32 arg0, s32 arg1);

extern "C" s32 race__adjustArg1By0x364_00439E00(s32 arg0, s32 arg1) {
    return func_00439D70(arg0, arg1 + 0x364);
}
