#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

f32 runtime__readFloatIndexedAt0x10Stride4(s32 arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 4) + arg0), f32 *, 0x10);
}
