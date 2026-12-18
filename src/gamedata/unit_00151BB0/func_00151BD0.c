#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 mCarModelHandle__copyRetained(s32, void *);                 /* extern */
s32 RefHandle__destroy_00154B08(void *, s32);             /* extern */
s32 mCarModelPS2__allocateHandle(void *);                      /* extern */

s32 func_00151BD0(s32 arg0) {
    s8 sp[0x10];
    mCarModelPS2__allocateHandle(sp);
    mCarModelHandle__copyRetained(arg0, sp);
    RefHandle__destroy_00154B08(sp, 2);
    return arg0;
}
