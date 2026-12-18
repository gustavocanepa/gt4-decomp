#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 race__storeAddress0x687E10At0x0();                            /* extern */

extern char D_00687B20[];
struct func_00435D10_arg0 {
    s32 unk0;
    s32 unk4;
};

void func_00435D10(struct func_00435D10_arg0 *arg0) {
    race__storeAddress0x687E10At0x0();
    arg0->unk4 = 0;
    arg0->unk0 = (s32)D_00687B20;
}
