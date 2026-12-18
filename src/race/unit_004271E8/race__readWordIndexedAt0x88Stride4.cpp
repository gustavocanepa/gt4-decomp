#include "types.h"

struct B { char pad[0x88]; s32 arr[1]; };

extern "C" s32 race__readWordIndexedAt0x88Stride4(struct B *arg0, s32 arg1) {
    return arg0->arr[arg1];
}
