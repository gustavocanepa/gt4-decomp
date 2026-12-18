#include "types.h"

extern "C" void engine__writeFloatIndexedAt0x64Stride4(void *arg0, s32 arg1, f32 arg2) {
    *(f32 *)((char *)arg0 + arg1 * 4 + 0x64) = arg2;
}
