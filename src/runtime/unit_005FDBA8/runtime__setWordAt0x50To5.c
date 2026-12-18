#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FE148_arg0 {
    char pad0[0x50];
    s32 unk50;
};

void runtime__setWordAt0x50To5(struct func_005FE148_arg0 *arg0) {
    arg0->unk50 = 5;
}
