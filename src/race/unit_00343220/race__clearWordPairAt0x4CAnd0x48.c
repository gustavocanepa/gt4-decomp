#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

struct func_00345BA8_arg0 {
    char pad0[0x48];
    s32 unk48;
    s32 unk4C;
};

void race__clearWordPairAt0x4CAnd0x48(struct func_00345BA8_arg0 *arg0) {
    arg0->unk48 = 0;
    arg0->unk4C = 0;
}
