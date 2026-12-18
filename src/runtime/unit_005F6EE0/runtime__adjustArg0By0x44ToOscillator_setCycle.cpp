struct Obj;

extern "C" void Oscillator__setCycle(Obj *arg0);

extern "C" void runtime__adjustArg0By0x44ToOscillator_setCycle(char *arg0) {
    Oscillator__setCycle((Obj *)(arg0 + 0x44));
}
