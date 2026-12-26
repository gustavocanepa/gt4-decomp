#include "conversion_allocator.h"
extern "C" int func_004C3A88(ConversionContext* t,unsigned short index) throw() {
if((unsigned short)(index-1) >= 0x1fff) return -1;
PoolEntry* e=&t->entries[index];
e->index=0xffff; e->size=0xffff; e->prev=0xffff; e->next=0xffff;
return 0;
}
