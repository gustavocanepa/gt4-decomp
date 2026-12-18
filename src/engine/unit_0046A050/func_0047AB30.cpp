#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

f32 func_00477460(s32);                             /* extern */
s32 engine__writeFloatAt0x40_0047DAA0(s32, f32);                    /* extern */

void func_0047AB30(s32 arg0, s32 arg1) {
    engine__writeFloatAt0x40_0047DAA0(arg0, func_00477460(arg1));
}
