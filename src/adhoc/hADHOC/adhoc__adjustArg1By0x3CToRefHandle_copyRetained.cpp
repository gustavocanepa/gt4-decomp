#include "types.h"

extern "C" void hModuleHandle__copyRetained(s32 arg0, s32 arg1);

extern "C" s32 adhoc__adjustArg1By0x3CToRefHandle_copyRetained(s32 arg0, s32 arg1) {
    hModuleHandle__copyRetained(arg0, arg1 + 0x3C);
    return arg0;
}
