#include "types.h"

extern "C" void acquireLock(s32 a0);
extern "C" void releaseLock(s32 a0);
extern "C" void func_00576968(s32 a0);

extern "C" void func_0010ADB8(s32 arg0) {
    s32 s0 = arg0 + 0x6C;

    acquireLock(s0);
    func_00576968(s0);
    releaseLock(s0);
}
