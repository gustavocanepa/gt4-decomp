#include "types.h"

extern "C" void pglTexGenf(s32 arg0, f32 arg1);

extern "C" void func_004519D8(void) {
    pglTexGenf(0, 1.0f);
}
