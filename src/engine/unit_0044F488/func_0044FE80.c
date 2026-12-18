#include "types.h"
void *memcpy(void *, const void *, unsigned int);

f32 engine__returnFloatBits0x40866665(s32);                             /* extern */
f32 func_0044FE10();                                /* extern */

f32 func_0044FE80(s32 arg0) {
    f32 temp_f20;

    temp_f20 = func_0044FE10();
    return engine__returnFloatBits0x40866665(arg0) * temp_f20 * temp_f20;
}
