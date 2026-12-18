#include "types.h"

extern "C" void func_005A6AB0(void *arg0, void *arg1, s32 arg2);

extern "C" void race__adjustArg0By0xB8C(void *arg0, void *arg1) {
    func_005A6AB0((char *)arg0 + 0xB8C, arg1, 0x20);
}
