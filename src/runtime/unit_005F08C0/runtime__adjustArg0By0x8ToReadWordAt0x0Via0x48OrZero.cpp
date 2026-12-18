#include "types.h"

extern "C" s32 race__readWordAt0x0Via0x48OrZero(void *arg0);

extern "C" s32 runtime__adjustArg0By0x8ToReadWordAt0x0Via0x48OrZero(char *arg0) {
    return race__readWordAt0x0Via0x48OrZero(arg0 + 8);
}
