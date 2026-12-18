#include "types.h"
void *memcpy(void *, const void *, unsigned int);

f32 engine__returnFloatBits0x41CE6665(s32);                             /* extern */
f32 func_0044FDE0();                                /* extern */

f32 func_0044FE40(s32 arg0) {
    f32 temp_f20;

    temp_f20 = func_0044FDE0();
    return engine__returnFloatBits0x41CE6665(arg0) * temp_f20 * temp_f20;
}
