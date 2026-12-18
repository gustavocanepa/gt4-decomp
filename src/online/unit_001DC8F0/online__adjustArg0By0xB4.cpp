#include "types.h"

extern "C" void func_005A6AB0(void *arg0, void *arg1, s32 arg2);

extern "C" void online__adjustArg0By0xB4(void *arg0, void *arg1) {
    func_005A6AB0((char *)arg0 + 0xB4, arg1, 0x100);
}
