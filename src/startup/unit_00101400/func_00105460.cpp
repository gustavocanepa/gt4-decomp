#include "types.h"

extern "C" void startup__writeWordTripleAt0x18_0x8_0x10(s32 arg0);
extern "C" void startup__writeWordTripleAt0x1C_0xC_0x14(s32 arg0, s32 arg2);

extern "C" void func_00105460(s32 arg0, s32 arg1, s32 arg2) {
    startup__writeWordTripleAt0x18_0x8_0x10(arg0);
    startup__writeWordTripleAt0x1C_0xC_0x14(arg0, arg2);
}
