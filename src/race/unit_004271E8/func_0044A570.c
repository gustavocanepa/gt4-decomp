#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 race__readWordAt0x4Via0x0_0044A548(s32 *arg0);                       /* extern */

s32 func_0044A570(s32 *arg0) {
    return *arg0 + (race__readWordAt0x4Via0x0_0044A548(arg0) * 0x10) + 8;
}
