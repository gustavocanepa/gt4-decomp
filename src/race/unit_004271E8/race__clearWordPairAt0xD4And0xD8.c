#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

struct func_004271E8_arg0 {
    char pad0[0xD4];
    s32 unkD4;
    s32 unkD8;
};

void race__clearWordPairAt0xD4And0xD8(struct func_004271E8_arg0 *arg0) {
    arg0->unkD8 = 0;
    arg0->unkD4 = 0;
}
