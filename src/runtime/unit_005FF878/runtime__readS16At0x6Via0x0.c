#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

s16 runtime__readS16At0x6Via0x0(void **arg0) {
    return M2C_FIELD(*arg0, s16 *, 6);
}
