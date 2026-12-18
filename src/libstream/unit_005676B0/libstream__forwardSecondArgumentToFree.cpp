#include "types.h"

extern void free(s32);

void libstream__forwardSecondArgumentToFree(s32 a0, s32 a1)
{
    free(a1);
}
