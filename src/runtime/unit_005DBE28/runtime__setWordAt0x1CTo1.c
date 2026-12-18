#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005DCE08_arg0 {
    char pad0[0x1C];
    s32 unk1C;
};

void runtime__setWordAt0x1CTo1(struct func_005DCE08_arg0 *arg0) {
    arg0->unk1C = 1;
}
