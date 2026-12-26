/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_allocator.h"
typedef unsigned int u32;
extern "C" int func_004C3DA0(ConversionContext *, unsigned int) throw();
extern "C" void func_004C3E50(ConversionContext *arg0, void *arg1) {
    if (arg1 != 0) {
        u32 d = (unsigned char *)arg1 - (unsigned char *)arg0->entries;
        if ((d & 7) == 0) {
            return (void)func_004C3DA0(arg0, ((d >> 3) - 1) & 0xFFFF);
        }
    }
}
