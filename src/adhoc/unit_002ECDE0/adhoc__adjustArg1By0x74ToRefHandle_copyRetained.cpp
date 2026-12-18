#include "types.h"

extern "C" void hArrayHandle__copyRetained(s32 arg0, s32 arg1);

extern "C" s32 adhoc__adjustArg1By0x74ToRefHandle_copyRetained(s32 arg0, s32 arg1) {
    s32 s0 = arg0;
    hArrayHandle__copyRetained(arg0, arg1 + 0x74);
    return s0;
}
