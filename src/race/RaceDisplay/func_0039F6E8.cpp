#include "types.h"

extern "C" void pglMatrixMode(s32 arg0);
extern "C" void func_004A5400(void);

extern "C" void func_0039F6E8(void) {
    pglMatrixMode(1);
    func_004A5400();
    pglMatrixMode(0);
}
