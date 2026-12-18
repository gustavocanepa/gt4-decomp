#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CBB68_arg0 {
    char pad0[0x18];
    s32 unk18;
};

void runtime__setWordAt0x18To1(struct func_005CBB68_arg0 *arg0) {
    arg0->unk18 = 1;
}
