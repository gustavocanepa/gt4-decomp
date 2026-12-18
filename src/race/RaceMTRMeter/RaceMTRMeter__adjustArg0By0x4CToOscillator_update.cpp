#include "types.h"

extern "C" void Oscillator__update(s32 arg0);

extern "C" void RaceMTRMeter__adjustArg0By0x4CToOscillator_update(char *arg0) {
    Oscillator__update((s32)(arg0 + 0x4C));
}
