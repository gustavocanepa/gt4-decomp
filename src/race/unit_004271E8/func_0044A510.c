#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 race__readWordAt0x0Via0x0_0044A500();                                /* extern */

s32 func_0044A510(void) {
    return race__readWordAt0x0Via0x0_0044A500() == 0x464E4944;
}
