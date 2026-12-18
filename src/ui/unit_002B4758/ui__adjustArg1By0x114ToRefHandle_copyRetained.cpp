#include "types.h"

extern "C" void hFunctionObjectHandle__copyRetained(s32 arg0, s32 arg1);

extern "C" s32 ui__adjustArg1By0x114ToRefHandle_copyRetained(s32 arg0, s32 arg1) {
    s32 s0 = arg0;

    hFunctionObjectHandle__copyRetained(arg0, arg1 + 0x114);
    return s0;
}
