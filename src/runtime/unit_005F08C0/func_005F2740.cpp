#include "types.h"

extern "C" void adhoc__deallocateAligned(s32 arg0, s32 arg1, s32 arg2, const char *arg3);

extern "C" void func_005F2740(s32 arg0, s32 arg1) {
    adhoc__deallocateAligned(arg0, arg1, 4, "RefCounter");
}
