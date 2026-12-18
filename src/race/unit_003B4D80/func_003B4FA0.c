#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 race__readWordAt0x71C(s32);                             /* extern */

struct func_003B4FA0_arg0 {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x11C8];
    s32 unk11E4;
};

void func_003B4FA0(struct func_003B4FA0_arg0 *arg0) {
    arg0->unk11E4 = race__readWordAt0x71C(arg0->unk18);
}
