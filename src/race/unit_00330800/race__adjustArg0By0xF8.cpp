#include "types.h"

extern "C" void func_005CD8E8(s32 arg0);

extern "C" void race__adjustArg0By0xF8(s32 arg0) {
    func_005CD8E8(arg0 + 0xF8);
}
