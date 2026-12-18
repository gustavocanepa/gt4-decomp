#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_006009B8_arg0 {
    char pad0[0x2408];
    s32 unk2408;
};

void runtime__setWordAt0x2408To1(struct func_006009B8_arg0 *arg0) {
    arg0->unk2408 = 1;
}
