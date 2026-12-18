#include "types.h"

extern s32 D_0064C3E4;

extern "C" void acquireLock(s32 arg0);

extern "C" void func_0054BEA0(void) {
    acquireLock(D_0064C3E4 + 0x34);
}
