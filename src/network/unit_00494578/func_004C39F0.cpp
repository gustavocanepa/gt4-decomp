/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_allocator.h"
extern "C" void func_004C39F0(ConversionContext *p, int *out1, int *out2) {
 if(out1) *out1=*p->maxUsed*8;
 if(out2) {
 if(*p->initialized==1) *out2=(0x1fff-*p->freeCount)*8;
 else *out2=(0x2000-*p->freeCount)*8;
 }
}
