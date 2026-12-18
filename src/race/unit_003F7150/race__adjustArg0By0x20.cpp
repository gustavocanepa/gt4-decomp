#include "types.h"

extern "C" void func_005F5040(s32 arg0);

extern "C" void race__adjustArg0By0x20(char *arg0) {
    func_005F5040((s32)(arg0 + 0x20));
}
