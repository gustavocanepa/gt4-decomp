#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 race__pass4AsArg0ToAlignUpTo16(s32);                             /* extern */
s32 race__pass172AsArg0ToAlignUpTo16(s32);                             /* extern */
s32 race__pass5AsArg0ToAlignUpTo16(s32);                             /* extern */
s32 race__pass600AsArg0ToAlignUpTo16(s32);                             /* extern */
s32 race__pass80AsArg0ToAlignUpTo16(s32);                             /* extern */
s32 alignUpTo16(s32);                             /* extern */
s32 func_0043DAC8(s32);                             /* extern */

void func_00437428(s32 arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s0_6;

    temp_s0 = alignUpTo16(0x11C0);
    temp_s0_2 = temp_s0 + race__pass4AsArg0ToAlignUpTo16(arg0 + 0x11C8);
    temp_s0_3 = temp_s0_2 + func_0043DAC8(arg0 + 0x11D0);
    temp_s0_4 = temp_s0_3 + race__pass172AsArg0ToAlignUpTo16(arg0 + 0x1344);
    temp_s0_5 = temp_s0_4 + race__pass600AsArg0ToAlignUpTo16(arg0 + 0x13F4);
    temp_s0_6 = temp_s0_5 + race__pass80AsArg0ToAlignUpTo16(arg0 + 0x1650);
    alignUpTo16(temp_s0_6 + race__pass5AsArg0ToAlignUpTo16(arg0 + 0x16A4));
}
