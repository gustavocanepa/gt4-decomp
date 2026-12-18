#include "types.h"

extern "C" void func_001C5D70(s32 arg0);

extern "C" void media__adjustArg0By0x8(s32 arg0) {
    func_001C5D70(arg0 + 8);
}
