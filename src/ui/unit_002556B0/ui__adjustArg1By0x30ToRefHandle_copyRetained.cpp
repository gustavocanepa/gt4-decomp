#include "types.h"

extern "C" void mWindowContextHandle__copyRetained(s32 arg0, s32 arg1);

extern "C" s32 ui__adjustArg1By0x30ToRefHandle_copyRetained(s32 arg0, s32 arg1) {
    s32 s0 = arg0;
    mWindowContextHandle__copyRetained(s0, arg1 + 0x30);
    return s0;
}
