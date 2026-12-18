#include "types.h"

extern "C" s32 race__return504(s32 arg0);
extern "C" void memcpy(s32 arg0, s32 arg1, s32 arg2);

extern "C" s32 func_00432550(s32 arg0, s32 arg1) {
    s32 temp = race__return504(arg0);
    memcpy(arg1, arg0, temp);
    return arg1 + race__return504(arg0);
}
