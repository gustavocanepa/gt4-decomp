#include "types.h"

extern "C" s32 libstream__storeAddress0x689F78At0x0(s32 *arg0);
extern char D_00689F28[];

extern "C" void func_0057DA80(s32 *arg0, s32 arg1, s32 arg2) {
    libstream__storeAddress0x689F78At0x0(arg0);
    arg0[1] = arg1;
    arg0[2] = arg2 - 1;
    arg0[0] = (s32)D_00689F28;
    arg0[3] = 0;
}
