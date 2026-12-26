#include "types.h"

extern "C" void RaceSoundStop(void *arg0, s32 arg1);

extern "C" void Pitmen__stopSound(s32 arg0) {
    RaceSoundStop((char *)arg0 + 0x98E8, 1);
}
