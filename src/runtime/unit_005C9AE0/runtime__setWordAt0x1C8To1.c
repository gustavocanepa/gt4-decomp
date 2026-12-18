#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005D4C08_arg0 {
    char pad0[0x1C8];
    s32 unk1C8;
};

void runtime__setWordAt0x1C8To1(struct func_005D4C08_arg0 *arg0) {
    arg0->unk1C8 = 1;
}
