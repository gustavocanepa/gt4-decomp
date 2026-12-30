#include "types.h"

extern "C" void func_0042E968(void *arg0, u64 arg1, u64 *arg2, s32 arg3);

extern "C" void func_0042EA18(void *arg0, u64 arg1) {
    func_0042E968(arg0, arg1, (u64 *)((char *)arg0 + 8), 0x400);
}
