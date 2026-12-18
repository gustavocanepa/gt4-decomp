#include "types.h"

struct B { char pad[0x24]; s32 arr[1]; };

extern "C" void ui__writeWordIndexedAt0x24Stride4(struct B *arg0, s32 arg1, s32 arg2) {
    arg0->arr[arg1] = arg2;
}
