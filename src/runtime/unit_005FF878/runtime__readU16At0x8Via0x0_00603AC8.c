#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

u16 runtime__readU16At0x8Via0x0_00603AC8(void **arg0) {
    return M2C_FIELD(*arg0, u16 *, 8);
}
