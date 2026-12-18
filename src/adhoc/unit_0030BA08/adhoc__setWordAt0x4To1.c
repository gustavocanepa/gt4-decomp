#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0030C338_arg0 {
    u8 pad0[0x4];
    s32 unk4;
};

void adhoc__setWordAt0x4To1(struct func_0030C338_arg0 *arg0) {
    arg0->unk4 = 1;
}
