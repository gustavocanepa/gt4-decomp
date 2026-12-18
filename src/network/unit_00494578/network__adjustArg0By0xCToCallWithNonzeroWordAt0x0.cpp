typedef int s32;

extern "C" void network__callWithNonzeroWordAt0x0(s32 arg0);

extern "C" void network__adjustArg0By0xCToCallWithNonzeroWordAt0x0(s32 arg0) {
    network__callWithNonzeroWordAt0x0(arg0 + 0xC);
}
