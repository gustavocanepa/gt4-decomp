#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 race__pass9220AsArg0ToAlignUpTo16(s32);                             /* extern */
s32 func_0042F560(s32);                             /* extern */
s32 race__pass136AsArg0ToAlignUpTo16(s32);                             /* extern */
s32 race__pass264AsArg0ToAlignUpTo16(s32);                             /* extern */
s32 func_00431400(s32);                             /* extern */
s32 func_004325F0(s32);                             /* extern */
s32 func_00433CC0(s32);                             /* extern */
s32 func_00435A70(s32);                             /* extern */
s32 race__pass116AsArg0ToAlignUpTo16(s32);                             /* extern */
s32 alignUpTo16(s32);                             /* extern */
s32 race__pass36AsArg0ToAlignUpTo16(s32);                             /* extern */

void func_0043B050(s32 arg0) {
    s32 temp_s0;
    s32 temp_s0_10;
    s32 temp_s0_11;
    s32 temp_s0_12;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s0_6;
    s32 temp_s0_7;
    s32 temp_s0_8;
    s32 temp_s0_9;

    temp_s0 = alignUpTo16(0x218);
    temp_s0_2 = temp_s0 + func_0042F560(arg0 + 0x220);
    temp_s0_3 = temp_s0_2 + func_00435A70(arg0 + 0xB8E8);
    temp_s0_4 = temp_s0_3 + func_00431400(arg0 + 0x13AE0);
    temp_s0_5 = temp_s0_4 + func_00433CC0(arg0 + 0x146E8);
    temp_s0_6 = temp_s0_5 + func_00433CC0(arg0 + 0x262F8);
    temp_s0_7 = temp_s0_6 + func_004325F0(arg0 + 0x26BE8);
    temp_s0_8 = temp_s0_7 + race__pass9220AsArg0ToAlignUpTo16(arg0 + 0x36208);
    temp_s0_9 = temp_s0_8 + race__pass264AsArg0ToAlignUpTo16(arg0 + 0x38618);
    temp_s0_10 = temp_s0_9 + race__pass264AsArg0ToAlignUpTo16(arg0 + 0x38728);
    temp_s0_11 = temp_s0_10 + race__pass116AsArg0ToAlignUpTo16(arg0 + 0x38838);
    temp_s0_12 = temp_s0_11 + race__pass136AsArg0ToAlignUpTo16(arg0 + 0x388B0);
    alignUpTo16(temp_s0_12 + race__pass36AsArg0ToAlignUpTo16(arg0 + 0x38940));
}
