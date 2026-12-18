#include "types.h"

extern "C" void acquireLock(s32 arg0);

extern "C" void runtime__adjustArg0By0xD8ToAcquireLock(s32 arg0) {
    acquireLock(arg0 + 0xD8);
}
