#include "types.h"

extern "C" void startup__writeWordTripleAt0x1C_0xC_0x14(void *arg0, s32 arg1) {
    *(volatile s32 *)((char *)arg0 + 0x1C) = arg1;
    *(volatile s32 *)((char *)arg0 + 0xC) = arg1;
    *(volatile s32 *)((char *)arg0 + 0x14) = 0;
}
