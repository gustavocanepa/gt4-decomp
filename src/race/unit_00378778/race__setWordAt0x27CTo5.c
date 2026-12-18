#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00379F98_arg0 {
    char pad0[0x27C];
    s32 unk27C;
};

void race__setWordAt0x27CTo5(struct func_00379F98_arg0 *arg0) {
    arg0->unk27C = 5;
}
