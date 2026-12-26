#include "types.h"

extern "C" void *func_00575E60(int align, unsigned size);

extern "C" s32 func_00575E80(s32 arg0) {
    return (s32)func_00575E60(0x1000, arg0);
}
