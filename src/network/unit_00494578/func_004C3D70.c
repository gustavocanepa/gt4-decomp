#include "conversion_allocator.h"
extern void *func_004C3C90(ConversionContext *, unsigned short);
extern unsigned short func_004C3D50(int);

void *func_004C3D70(ConversionContext *allocator, int bytes)
{
    return func_004C3C90(allocator, func_004C3D50(bytes & 0xFFFF));
}
