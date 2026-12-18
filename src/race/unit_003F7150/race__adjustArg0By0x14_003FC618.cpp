#include "types.h"

extern "C" void func_005F5040(s32 arg0);

extern "C" void race__adjustArg0By0x14_003FC618(s32 arg0) {
    func_005F5040(arg0 + 0x14);
}
