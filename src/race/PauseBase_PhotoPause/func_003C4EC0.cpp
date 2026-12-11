#include "types.h"

extern "C" void pgluTriangleStrip3fv(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

extern char D_006A2CE0[];

extern "C" void func_003C4EC0(void) {
    pgluTriangleStrip3fv(3, D_006A2CE0, 0, 0, 0, 0);
}
