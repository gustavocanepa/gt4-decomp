#include "types.h"

extern "C" void hModuleHandle__copyRetained(s32 arg0, s32 arg1);

extern "C" s32 adhoc__adjustArg1By0x38ToRefHandle_copyRetained(s32 arg0, s32 arg1) {
    s32 s0 = arg0;
    hModuleHandle__copyRetained(s0, arg1 + 0x38);
    return s0;
}
