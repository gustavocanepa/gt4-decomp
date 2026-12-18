/* compiler: ee-gcc2.96-nsa-nosib */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 libstream__subtract0x40FromInput(s32);                         /* extern */
s32 func_00578B50(s32, s32);                /* extern */

void func_004AD868(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    libstream__subtract0x40FromInput(func_00578B50(3, 0));
}
