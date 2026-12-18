#include "types.h"

extern "C" void func_005A6AB0(void *arg0, void *arg1, s32 arg2);

extern "C" void online__adjustArg0By0x1D0(void *arg0, void *arg1) {
    func_005A6AB0((char *)arg0 + 0x1D0, arg1, 0x21);
}
