#include "types.h"

extern "C" void acquireLock(s32 arg0);
extern "C" void releaseLock(s32 arg0);
extern "C" void func_0057CB00(s32 arg0, s32 arg1);

extern "C" void func_0055EEC0(s32 arg0, s32 arg1) {
    acquireLock(arg0);
    func_0057CB00(arg0 + 0x40, arg1 + 8);
    releaseLock(arg0);
}
