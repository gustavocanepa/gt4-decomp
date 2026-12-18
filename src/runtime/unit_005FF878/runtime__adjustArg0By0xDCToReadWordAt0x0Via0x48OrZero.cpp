typedef int s32;

extern "C" void race__readWordAt0x0Via0x48OrZero(s32 arg0);

extern "C" void runtime__adjustArg0By0xDCToReadWordAt0x0Via0x48OrZero(s32 arg0) {
    race__readWordAt0x0Via0x48OrZero(arg0 + 0xDC);
}
