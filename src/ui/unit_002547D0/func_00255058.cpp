#include "types.h"

extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern "C" void func_00255058(void *arg0) {
    if (arg0 != 0) {
        adhoc__deallocateAligned(arg0, 0x24, 4, "delete_NavigateBox");
    }
}
