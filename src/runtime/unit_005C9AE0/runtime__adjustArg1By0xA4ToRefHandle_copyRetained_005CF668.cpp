#include "types.h"

extern "C" void RefHandle__copyRetained_00309360(s32 arg0, s32 arg1);

extern "C" s32 runtime__adjustArg1By0xA4ToRefHandle_copyRetained_005CF668(s32 arg0, s32 arg1) {
    s32 s0 = arg0;
    RefHandle__copyRetained_00309360(s0, arg1 + 0xA4);
    return s0;
}
