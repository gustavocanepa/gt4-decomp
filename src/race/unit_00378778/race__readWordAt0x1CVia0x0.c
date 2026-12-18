#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

s32 race__readWordAt0x1CVia0x0(void **arg0) {
    return M2C_FIELD(*arg0, s32 *, 0x1C);
}
