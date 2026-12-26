/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

extern "C" MemoryRange func_00579CB8(const MemoryRange &range, unsigned align) {
    if (align < 2)
        return range;
    unsigned start = (unsigned)range.start;
    unsigned aligned = (start + align - 1) / align * align;
    unsigned skipped = aligned - start;
    unsigned size = range.size >= skipped ? range.size - skipped : 0;
    return MemoryRange((void *)aligned, size / align * align);
}
