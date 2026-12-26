#include "types.h"

extern "C" char D_008744D0[];
struct Heap;
extern "C" void *func_005725A8(Heap *heap, unsigned size, unsigned align);

extern "C" s32 malloc(s32 arg0) {
    return (s32)func_005725A8((Heap *)D_008744D0, arg0, 0x10);
}
