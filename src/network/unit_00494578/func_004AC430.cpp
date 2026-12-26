#include "types.h"

extern "C" void *func_00575E60(int align, unsigned size);
extern "C" void *func_00578CF0(int align, unsigned size);

extern "C" void *func_004AC430(s32 size, s32 flag) {
    void *(*alloc)(int, unsigned);
    if (flag) alloc = func_00578CF0;
    else alloc = func_00575E60;
    return alloc(0x80, size);
}
