#include "types.h"

extern "C" s32 newlib__strtoul_005A7170(s32 arg0, s32 arg1, s32 arg2);

extern "C" s32 func_005A2FB0(s32 arg0) {
    return newlib__strtoul_005A7170(arg0, 0, 0xA);
}
