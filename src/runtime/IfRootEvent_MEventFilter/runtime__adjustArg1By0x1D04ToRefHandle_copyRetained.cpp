#include "types.h"

extern "C" void mProjectHandle__copyRetained(s32 arg0, s32 arg1);

extern "C" s32 runtime__adjustArg1By0x1D04ToRefHandle_copyRetained(s32 arg0, s32 arg1) {
    s32 s0 = arg0;
    mProjectHandle__copyRetained(s0, arg1 + 0x1D04);
    return s0;
}
