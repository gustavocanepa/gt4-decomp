#include "types.h"

extern "C" void func_00345F78(s32 arg0, s32 arg1, s32 arg2);

extern "C" void runtime__adjustArg0By0x8_005F4B50(s32 arg0, s32 arg1, s32 arg2) {
    func_00345F78(arg0 + 8, arg1, arg2);
}
