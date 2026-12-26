#include "conversion_allocator.h"
extern void *func_004C3D70(ConversionContext *, int);
void *func_004C8C20(void *allocator, int bytes)
{
    return func_004C3D70(allocator, bytes);
}
