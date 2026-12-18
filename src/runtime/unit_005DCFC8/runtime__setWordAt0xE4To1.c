#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005DD6B0_arg0 {
    char pad0[0xE4];
    s32 unkE4;
};

void runtime__setWordAt0xE4To1(struct func_005DD6B0_arg0 *arg0) {
    arg0->unkE4 = 1;
}
