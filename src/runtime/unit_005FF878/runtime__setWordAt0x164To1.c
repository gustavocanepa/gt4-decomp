#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0060EEF8_arg0 {
    char pad0[0x164];
    s32 unk164;
};

void runtime__setWordAt0x164To1(struct func_0060EEF8_arg0 *arg0) {
    arg0->unk164 = 1;
}
