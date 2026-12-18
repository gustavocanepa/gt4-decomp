#include "types.h"

extern "C" void mPipeHandle__copyRetained(s32 arg0, s32 arg1);

extern "C" s32 runtime__adjustArg1By0x1C4ToRefHandle_copyRetained(s32 arg0, s32 arg1) {
    s32 s0 = arg0;
    mPipeHandle__copyRetained(s0, arg1 + 0x1C4);
    return s0;
}
