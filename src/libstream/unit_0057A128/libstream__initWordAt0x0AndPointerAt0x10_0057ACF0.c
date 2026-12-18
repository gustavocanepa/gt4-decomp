#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00689EE0[];
struct func_0057ACF0_arg0 {
    s32 unk0;
    char pad4[0xC];
    s32 unk10;
};

s32 libstream__initWordAt0x0AndPointerAt0x10_0057ACF0(struct func_0057ACF0_arg0 *arg0, s32 arg1) {
    arg0->unk0 = arg1;
    arg0->unk10 = (s32)D_00689EE0;
}
