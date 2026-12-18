#include "types.h"

extern "C" void func_003A4910(void *arg0, s32 arg1);

extern "C" void race__adjustArg0By0x13F0(char *arg0, s32 arg1, s32 arg2) {
    func_003A4910(arg0 + 0x13F0, arg2);
}
