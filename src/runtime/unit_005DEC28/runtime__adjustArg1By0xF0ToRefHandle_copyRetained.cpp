#include "types.h"

extern "C" void RefHandle__copyRetained_00309360(s32 arg0, s32 arg1);

extern "C" s32 runtime__adjustArg1By0xF0ToRefHandle_copyRetained(s32 arg0, s32 arg1) {
    s32 s0 = arg0;
    RefHandle__copyRetained_00309360(s0, arg1 + 0xF0);
    return s0;
}
