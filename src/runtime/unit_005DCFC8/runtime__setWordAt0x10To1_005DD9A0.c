#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005DD9A0_arg0 {
    char pad0[0x10];
    s32 unk10;
};

void runtime__setWordAt0x10To1_005DD9A0(struct func_005DD9A0_arg0 *arg0) {
    arg0->unk10 = 1;
}
