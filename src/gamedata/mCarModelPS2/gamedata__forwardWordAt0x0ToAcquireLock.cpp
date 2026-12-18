#include "types.h"

extern "C" void acquireLock(s32 arg0);

extern "C" void gamedata__forwardWordAt0x0ToAcquireLock(s32 *arg0) {
    acquireLock(*arg0);
}
