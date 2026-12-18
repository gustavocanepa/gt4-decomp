#include "types.h"

extern "C" s32 race__return4_00431358(s32 arg0);
extern "C" void memcpy(s32 arg0, s32 arg1, s32 arg2);

extern "C" s32 func_00431360(s32 arg0, s32 arg1) {
    s32 temp = race__return4_00431358(arg0);
    memcpy(arg1, arg0, temp);
    return arg1 + race__return4_00431358(arg0);
}
