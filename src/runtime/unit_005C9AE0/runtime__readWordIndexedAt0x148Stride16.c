#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

s32 runtime__readWordIndexedAt0x148Stride16(s32 arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x10) + arg0), s32 *, 0x148);
}
