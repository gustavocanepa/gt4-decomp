#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 *race__readWordAt0x0Plus0x1C_00385B48(s32);                            /* extern */
s32 *race__readWordAt0x0Plus0x20_00385B58(s32);                            /* extern */
s32 *race__readWordAt0x0Plus0x24_00385B68(s32);                            /* extern */
s32 *race__readWordAt0x0Plus0x30_00385B98(s32);                            /* extern */

void func_00414578(s32 *arg0) {
    *race__readWordAt0x0Plus0x1C_00385B48(*arg0) = 0;
    *race__readWordAt0x0Plus0x30_00385B98(*arg0) = 0;
    *race__readWordAt0x0Plus0x20_00385B58(*arg0) = 0;
    *race__readWordAt0x0Plus0x24_00385B68(*arg0) = 0;
}
