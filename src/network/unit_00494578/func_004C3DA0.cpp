/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_allocator.h"
extern "C" int func_004C3A88(ConversionContext *, unsigned short) throw();
extern "C" int func_004C3DA0(ConversionContext *t, unsigned int rawIndex) throw() {
 unsigned short index = rawIndex;
 if ((unsigned short)(index-1) >= 0x1fff) return -1;
 PoolEntry *e = t->entries + index;
 if (e->prev == 0xffff) return -1;
 *t->lastIndex = 0;
 PoolEntry *prev = t->entries + e->prev;
 prev->next = e->next;
 if (e->next != 0xffff) {
  PoolEntry *next = t->entries + e->next;
  next->prev = e->prev;
 }
 *t->freeCount = *t->freeCount + e->size + 1;
 func_004C3A88(t,index);
 return 0;
}
