#include "types.h"
struct Obj;

extern "C" void Oscillator__setWaveform(Obj *arg0, f32 fparg0, f32 fparg1);

extern "C" void runtime__adjustArg0By0x44ToOscillator_setWaveform(char *arg0, f32 fparg0, f32 fparg1) {
    Oscillator__setWaveform((Obj *)(arg0 + 0x44), fparg0, fparg1);
}
