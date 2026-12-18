#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0060B2B0_arg0 {
    char pad0[0x38];
    s32 unk38;
};

void runtime__setWordAt0x38To1(struct func_0060B2B0_arg0 *arg0) {
    arg0->unk38 = 1;
}
