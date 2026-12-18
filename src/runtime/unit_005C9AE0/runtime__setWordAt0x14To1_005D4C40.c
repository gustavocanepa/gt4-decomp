#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005D4C40_arg0 {
    char pad0[0x14];
    s32 unk14;
};

void runtime__setWordAt0x14To1_005D4C40(struct func_005D4C40_arg0 *arg0) {
    arg0->unk14 = 1;
}
