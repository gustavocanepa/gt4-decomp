#include "libstream/thread.h"

extern "C" void *func_00575E60(int align, unsigned size);
extern "C" void func_00577F80(void);
extern "C" void *func_00578CF0(int align, unsigned size) {
    void *block;
    while ((block = func_00575E60(align, size)) == 0)
        func_00577F80();
    return block;
}
