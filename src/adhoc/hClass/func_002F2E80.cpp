#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 adhoc__writeWordAt0x2C(s32, s32);                    /* extern */
s32 func_00305550(s32);                         /* extern */
s32 func_00306780(s32, s32, s32);       /* extern */

extern char D_002F2D78[];
extern char HSymbol__special_new_002F3AA0[];
void func_002F2E80(s32 *arg0, s32 arg1, s32 arg2) {
    func_00305550(*arg0);
    adhoc__writeWordAt0x2C(*arg0, arg2);
    func_00306780(*arg0, (s32)HSymbol__special_new_002F3AA0, (s32)D_002F2D78);
}
