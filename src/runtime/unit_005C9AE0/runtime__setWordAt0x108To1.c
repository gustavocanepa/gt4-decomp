#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005D2FA0_arg0 {
    char pad0[0x108];
    s32 unk108;
};

void runtime__setWordAt0x108To1(struct func_005D2FA0_arg0 *arg0) {
    arg0->unk108 = 1;
}
