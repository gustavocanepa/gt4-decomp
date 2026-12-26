#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 func_00386610(void *);                             /* extern */
s32 func_00412018(void *);                      /* extern */

struct func_00411FB0_arg0 {
    char pad0[0x10];
    s32 unk10;
};

void func_00411FB0(struct func_00411FB0_arg0 *arg0) {
    if (func_00386610((void *)arg0->unk10) == 1) {
        func_00412018(arg0);
        return;
    }
    if (func_00386610((void *)arg0->unk10) == 4) {
        func_00412018(arg0);
    }
}
