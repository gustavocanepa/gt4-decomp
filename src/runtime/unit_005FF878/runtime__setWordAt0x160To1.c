#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0060EF08_arg0 {
    char pad0[0x160];
    s32 unk160;
};

void runtime__setWordAt0x160To1(struct func_0060EF08_arg0 *arg0) {
    arg0->unk160 = 1;
}
