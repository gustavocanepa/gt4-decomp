#include "types.h"

extern "C" void func_005A6AB0(void *arg0, void *arg1, s32 arg2);

extern "C" void race__adjustArg0By0x30(void *arg0, void *arg1) {
    func_005A6AB0((char *)arg0 + 0x30, arg1, 0x10);
}
