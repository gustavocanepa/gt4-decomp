/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_allocator.h"
typedef unsigned short u16;
extern "C" int func_004C3AD0(ConversionContext *t, u16 prev, u16 index) throw() {
    if ((u16)(index - 1) >= 0x1fff) return -1;
    PoolEntry *e = t->entries + index;
    PoolEntry *p = t->entries + prev;
    e->prev = prev;
    if (((u16) p->next) != 0xffff) {
        PoolEntry *next = t->entries + ((u16) p->next);
        next->prev = index;
    }
    e->next = p->next;
    p->next = index;
    *t->freeCount = *t->freeCount - e->size - 1;
    int used = 0x2000 - *t->freeCount;
    if (*t->maxUsed < used) *t->maxUsed = used;
    return 0;
}
