#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_003D3080(s32);                         /* extern */
s32 func_003D30D0(s32);                         /* extern */
s32 func_003D3120(s32);                         /* extern */
s32 func_003D3170(s32);                         /* extern */
s32 func_003D31C0(s32);                         /* extern */
s32 race__clearWordAt0x9680(s32);                         /* extern */

void func_0033CC88(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x3628;
    func_003D3080(temp_s0);
    func_003D30D0(temp_s0);
    func_003D3120(temp_s0);
    func_003D3170(temp_s0);
    func_003D31C0(temp_s0);
    race__clearWordAt0x9680(temp_s0);
}
