#include "types.h"

struct B { char pad[0x98]; s32 arr[1]; };

extern "C" s32 ui__readWordIndexedAt0x98Stride4(struct B *arg0, s32 arg1) {
    return arg0->arr[arg1];
}
