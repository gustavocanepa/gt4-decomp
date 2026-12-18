#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_00574DA8(s32, s32);                /* extern */
s32 libstream__resetVptrAndDeleteIfOwned_0057CA38(void *, s32);             /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char D_00689EB0[];
struct func_00578F48_arg0 {
    char pad0[0x8];
    s32 unk8;
};

void func_00578F48(void *arg0, s32 arg1) {
    ((struct func_00578F48_arg0 *)arg0)->unk8 = (s32)D_00689EB0;
    func_00574DA8(arg0 + 0xC, 2);
    libstream__resetVptrAndDeleteIfOwned_0057CA38(arg0, 0);
    if (arg1 & 1) {
        func_005C1628(arg0);
    }
}
