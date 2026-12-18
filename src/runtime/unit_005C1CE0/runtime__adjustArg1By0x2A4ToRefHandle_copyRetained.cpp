#include "types.h"

extern "C" void mCarModelHandle__copyRetained(s32 arg0, s32 arg1);

extern "C" s32 runtime__adjustArg1By0x2A4ToRefHandle_copyRetained(s32 arg0, s32 arg1) {
    s32 s0 = arg0;
    mCarModelHandle__copyRetained(s0, arg1 + 0x2A4);
    return s0;
}
