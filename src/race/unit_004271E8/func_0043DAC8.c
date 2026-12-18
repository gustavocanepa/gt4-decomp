#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 alignUpTo16(s32);                         /* extern */
s32 race__return96(s32);                             /* extern */

void func_0043DAC8(s32 arg0) {
    s32 temp_a0;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;

    var_s0 = arg0 + 4;
    var_s1 = 1;
    var_s2 = 0;
    do {
        temp_a0 = var_s0;
        var_s0 += 0xB8;
        var_s1 -= 1;
        var_s2 += race__return96(temp_a0);
    } while (var_s1 >= 0);
    alignUpTo16(var_s2);
}
