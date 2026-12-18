#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 race__pass324AsArg0ToAlignUpTo16(s32);                             /* extern */
s32 func_00437428(s32);                             /* extern */
s32 alignUpTo16(s32);                             /* extern */
s32 func_0043B050(s32);                             /* extern */

void func_0043AA00(s32 arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;

    temp_s0 = alignUpTo16(0x10);
    temp_s0_2 = temp_s0 + func_0043B050(arg0 + 0x348);
    temp_s0_3 = temp_s0_2 + func_00437428(arg0 + 0x38CB0);
    alignUpTo16(temp_s0_3 + race__pass324AsArg0ToAlignUpTo16(arg0 + 0x3A368));
}
