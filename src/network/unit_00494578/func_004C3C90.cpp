/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_allocator.h"
typedef unsigned short u16;
extern "C" void func_004C3A48(void *);
extern "C" int func_004C3B80(ConversionContext *, u16 *, u16 *, u16 *) throw();
extern "C" int func_004C3AD0(ConversionContext *, u16, u16) throw();
extern "C" void *func_004C3C90(ConversionContext *o, u16 value) {
 u16 a,b,c;
 c = value;
 if (*o->initialized == 0) func_004C3A48(o);
 if (func_004C3B80(o, &a, &b, &c) == -1) return 0;
 u16 *p = o->lastIndex;
 if (*p < b) *p = b;
 PoolEntry *e = o->entries + b;
 e->index = b;
 e->size = c;
 func_004C3AD0(o, a, b);
 return o->entries + (u16)(b + 1);
}
