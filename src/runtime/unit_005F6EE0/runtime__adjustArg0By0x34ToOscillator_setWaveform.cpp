#include "types.h"

struct S003A9738;

extern "C" void Oscillator__setWaveform(struct S003A9738 *arg0, s32 arg1, s32 arg2);

extern "C" void runtime__adjustArg0By0x34ToOscillator_setWaveform(char *arg0, s32 arg1, s32 arg2) {
    Oscillator__setWaveform((struct S003A9738 *)(arg0 + 0x34), arg1, arg2);
}
