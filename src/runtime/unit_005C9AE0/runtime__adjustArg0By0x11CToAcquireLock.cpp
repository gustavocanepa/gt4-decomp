#include "types.h"

extern "C" void acquireLock(s32 arg0);

extern "C" void runtime__adjustArg0By0x11CToAcquireLock(s32 arg0) {
    acquireLock(arg0 + 0x11C);
}
