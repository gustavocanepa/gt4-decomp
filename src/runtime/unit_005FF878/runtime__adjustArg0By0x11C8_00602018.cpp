#include "types.h"

struct Obj;

extern "C" s32 func_00435E08(struct Obj *arg0);

extern "C" s32 runtime__adjustArg0By0x11C8_00602018(char *arg0) {
    return func_00435E08((struct Obj *)(arg0 + 0x11C8));
}
