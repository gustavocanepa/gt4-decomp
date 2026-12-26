/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_allocator.h"
static inline void reset(PoolEntry *v, int n) {
    v->index = 0;
    v->size = 0;
    v->prev = n;
    v->next = n;
}
extern "C" void func_004C3A48(void *context) {
    ConversionContext *p = (ConversionContext *)context;
    reset(p->entries, -1);
    *p->initialized = 1;
    *p->freeCount = 0x1FFF;
    *p->lastIndex = 0;
}
