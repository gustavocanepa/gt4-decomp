#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

void runtime__writeFloatIndexedAt0x14Stride16(s32 arg0, s32 arg1, f32 fparg0) {
    M2C_FIELD(((arg1 * 0x10) + arg0), f32 *, 0x14) = fparg0;
}
