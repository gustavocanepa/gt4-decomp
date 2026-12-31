#include "types.h"

extern "C" int func_0042EA80(void *arg0, u64 arg1, u64 *arg2, s32 arg3);

extern "C" int func_0042EAE8(void *arg0, u64 arg1) {
    return func_0042EA80(arg0, arg1, (u64 *)((char *)arg0 + 0x2008), 0x80);
}
