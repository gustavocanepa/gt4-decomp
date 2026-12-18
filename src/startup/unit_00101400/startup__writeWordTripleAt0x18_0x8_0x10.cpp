#include "types.h"

extern "C" void startup__writeWordTripleAt0x18_0x8_0x10(void *arg0, s32 arg1) {
    *(volatile s32 *)((char *)arg0 + 0x18) = arg1;
    *(volatile s32 *)((char *)arg0 + 0x8) = arg1;
    *(volatile s32 *)((char *)arg0 + 0x10) = 0;
}
