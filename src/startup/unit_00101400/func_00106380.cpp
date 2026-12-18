#include "types.h"

extern "C" void pglDisplayMask(s32 arg0);
extern "C" void pglSyncV(s32 arg0);

extern "C" void func_00106380(void) {
    pglSyncV(1);
    pglDisplayMask(0);
}
