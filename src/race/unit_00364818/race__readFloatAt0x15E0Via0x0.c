#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

f32 race__readFloatAt0x15E0Via0x0(void **arg0) {
    return M2C_FIELD(*arg0, f32 *, 0x15E0);
}
