#include "types.h"

extern "C" s32 race__return504(s32 arg0);
extern "C" void memcpy(s32 arg0, s32 arg1, s32 arg2);

extern "C" s32 func_004325A0(s32 arg0, s32 arg1) {
    s32 t = race__return504(arg0);
    memcpy(arg0, arg1, t);
    return arg1 + race__return504(arg0);
}
