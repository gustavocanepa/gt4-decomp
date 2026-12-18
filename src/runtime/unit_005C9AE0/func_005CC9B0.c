/* compiler: ee-gcc2.96-nsa-nosib */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 setFlagsAt0x1140(s32, s32, s32);           /* extern */

struct func_005CC9B0_arg0 {
    char pad0[0x10];
    s32 unk10;
};

void func_005CC9B0(struct func_005CC9B0_arg0 *arg0, s32 arg1) {
    setFlagsAt0x1140(arg0->unk10, 0x400, arg1 > 0);
}
