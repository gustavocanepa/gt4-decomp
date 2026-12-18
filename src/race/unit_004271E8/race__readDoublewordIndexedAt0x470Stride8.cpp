#include "types.h"

struct B { char pad[0x470]; s64 arr[1]; };

extern "C" s64 race__readDoublewordIndexedAt0x470Stride8(struct B *arg0, s32 arg1) {
    return arg0->arr[arg1];
}
