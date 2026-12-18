#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 ui__writeFloatPairAt0xD0And0xC8(s32, f32);                    /* extern */
s32 ui__writeFloatPairAt0xD4And0xCC(s32, f32);                    /* extern */

struct func_00194148_arg0 {
    char pad0[0xD8];
    s32 unkD8;
};

void func_00194148(void *arg0, f32 fparg0, f32 fparg1) {
    ui__writeFloatPairAt0xD4And0xCC(((struct func_00194148_arg0 *)arg0)->unkD8, fparg1);
    ui__writeFloatPairAt0xD0And0xC8(((struct func_00194148_arg0 *)arg0)->unkD8, fparg0);
}
