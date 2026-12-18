#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

s16 race__readS16At0x1648Via0x0(void **arg0) {
    return M2C_FIELD(*arg0, s16 *, 0x1648);
}
