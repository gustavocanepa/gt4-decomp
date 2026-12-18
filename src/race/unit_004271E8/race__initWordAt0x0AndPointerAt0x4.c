#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00688350[];
struct func_0044A478_arg0 {
    s32 unk0;
    s32 unk4;
};

s32 race__initWordAt0x0AndPointerAt0x4(struct func_0044A478_arg0 *arg0) {
    arg0->unk0 = 0;
    arg0->unk4 = (s32)D_00688350;
}
