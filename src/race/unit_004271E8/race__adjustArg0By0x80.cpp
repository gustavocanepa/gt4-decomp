#include "types.h"

extern "C" void func_005A609C(s32 arg0);

extern "C" void race__adjustArg0By0x80(s32 arg0) {
    func_005A609C(arg0 + 0x80);
}
